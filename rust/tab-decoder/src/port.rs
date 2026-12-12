use base64_simd::{AsOut, STANDARD, STANDARD_NO_PAD};

const MAX_INPUT: usize = 12 * 1024 * 1024;
const MAX_OUTPUT: usize = 9 * 1024 * 1024;
const ASCII_CHUNK: usize = 16 * 1024;
const _: () = assert!(ASCII_CHUNK.is_multiple_of(4));

fn decode_utf16(input: &[u16], output: &mut [u8]) -> Option<usize> {
    if input.is_empty()
        || input.len() > MAX_INPUT
        || !input.len().is_multiple_of(4)
        || output.len() < input.len() / 4 * 3
    {
        return None;
    }
    // Check all high bits before writing anything. A non-ASCII unit must
    // never be truncated into a valid base64 character (e.g. U+0141 -> A).
    if input.iter().fold(0u16, |bits, &unit| bits | unit) > 0x7f {
        return None;
    }

    // Complete quanta can be decoded independently. Only the very last
    // block may contain padding, even if the input ends on a block boundary.
    let mut ascii = [0u8; ASCII_CHUNK];
    let mut blocks = input.chunks(ASCII_CHUNK);
    let mut written = 0;
    while let Some(block) = blocks.next() {
        let bytes = &mut ascii[..block.len()];
        for (byte, &unit) in bytes.iter_mut().zip(block) {
            *byte = unit as u8;
        }
        let codec = if blocks.len() == 0 {
            STANDARD
        } else {
            STANDARD_NO_PAD
        };
        written += codec.decode(bytes, output[written..].as_out()).ok()?.len();
    }
    Some(written)
}

/// Decode one bounded, standard padded base64 payload from WebView2's UTF-16 CDP JSON.
/// Returns the byte count, or zero so the C++ caller can use its legacy decoder.
///
/// # Safety
/// `input` must point to `length` initialized, readable `u16` units, and `output`
/// to `capacity` writable bytes. The buffers must remain alive for this call.
/// The output must not overlap the input. Neither buffer may be accessed by
/// another thread while this function reads or writes it.
#[no_mangle]
// SAFETY: The caller keeps the UTF-16 input and separate initialized output live for this synchronous call.
pub unsafe extern "C" fn quietshare_base64_decode_utf16(
    input: *const u16,
    length: usize,
    output: *mut u8,
    capacity: usize,
) -> usize {
    if input.is_null()
        || output.is_null()
        || length == 0
        || length > MAX_INPUT
        || !length.is_multiple_of(4)
        || !(input as usize).is_multiple_of(std::mem::align_of::<u16>())
    {
        return 0;
    }
    let upper_bound = length / 4 * 3;
    if capacity < upper_bound || upper_bound > MAX_OUTPUT {
        return 0;
    }
    let Some(input_end) = (input as usize).checked_add(length * 2) else {
        return 0;
    };
    let Some(output_end) = (output as usize).checked_add(upper_bound) else {
        return 0;
    };
    if (input as usize) < output_end && (output as usize) < input_end {
        return 0;
    }
    // SAFETY: The caller owns live buffers as documented above. Null pointers,
    // alignment, bounded slice lengths and overlap are checked before borrowing.
    let (source, destination) = unsafe {
        (
            std::slice::from_raw_parts(input, length),
            std::slice::from_raw_parts_mut(output, upper_bound),
        )
    };
    decode_utf16(source, destination).unwrap_or(0)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn decode(text: &str) -> Option<Vec<u8>> {
        let source: Vec<u16> = text.encode_utf16().collect();
        let mut output = vec![0; text.len() / 4 * 3];
        let length = decode_utf16(&source, &mut output)?;
        output.truncate(length);
        Some(output)
    }

    #[test]
    fn standard_padding_and_bytes() {
        assert_eq!(decode("Zg=="), Some(b"f".to_vec()));
        assert_eq!(decode("Zm8="), Some(b"fo".to_vec()));
        assert_eq!(decode("Zm9v"), Some(b"foo".to_vec()));
        assert_eq!(decode("AAECA/7/"), Some(vec![0, 1, 2, 3, 254, 255]));
    }

    #[test]
    fn noncanonical_inputs_fall_back() {
        for text in [
            "", "Zg", "Zg=", "Zg===", "Zg==\n", "Zh==", "Zm9=", "____", "éAAA", "\0AAA", "====",
        ] {
            assert_eq!(decode(text), None, "{text:?}");
        }
        let mut output = [0u8; 3];
        assert_eq!(decode_utf16(&[0xd800, 0, 0, 0], &mut output), None);
        assert_eq!(decode_utf16(&[0xdc00, 0, 0, 0], &mut output), None);
        assert_eq!(decode_utf16(&[0xff21, 0x41, 0x41, 0x41], &mut output), None);
    }

    #[test]
    fn output_capacity_is_checked() {
        let source: Vec<u16> = "Zm9v".encode_utf16().collect();
        assert_eq!(decode_utf16(&source, &mut [0u8; 2]), None);
    }

    #[test]
    fn ffi_rejects_invalid_boundaries_without_dereferencing() {
        let source = [b'Z' as u16, b'g' as u16, b'=' as u16, b'=' as u16];
        let mut output = [0u8; 3];
        // SAFETY: These calls either supply valid disjoint slices or exercise
        // boundary checks that return before constructing any Rust reference.
        unsafe {
            assert_eq!(
                quietshare_base64_decode_utf16(std::ptr::null(), 4, output.as_mut_ptr(), 3),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(source.as_ptr(), 4, std::ptr::null_mut(), 3),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(source.as_ptr(), 0, output.as_mut_ptr(), 3),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(
                    source.as_ptr(),
                    MAX_INPUT + 4,
                    output.as_mut_ptr(),
                    3
                ),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(source.as_ptr(), 4, output.as_mut_ptr(), 2),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(source.as_ptr(), 3, output.as_mut_ptr(), 3),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(source.as_ptr(), 4, source.as_ptr() as *mut u8, 3),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(
                    (source.as_ptr() as *const u8).add(1) as *const u16,
                    4,
                    output.as_mut_ptr(),
                    3
                ),
                0
            );
            assert_eq!(
                quietshare_base64_decode_utf16(source.as_ptr(), 4, output.as_mut_ptr(), 3),
                1
            );
        }
        assert_eq!(output[0], b'f');
    }

    #[test]
    fn full_transport_bound_is_supported() {
        let source = vec![b'A' as u16; MAX_INPUT];
        let mut output = vec![0; MAX_OUTPUT];
        assert_eq!(decode_utf16(&source, &mut output), Some(MAX_OUTPUT));
        assert!(output.iter().all(|&value| value == 0));
        assert_eq!(decode_utf16(&[b'A' as u16; 3], &mut output), None);
    }

    #[test]
    fn chunk_boundaries_preserve_padded_and_unpadded_quanta() {
        for groups in [ASCII_CHUNK / 4 - 1, ASCII_CHUNK / 4, 2 * ASCII_CHUNK / 4] {
            for tail in [b"f".as_slice(), b"fo", b"foo"] {
                let mut expected = b"foo".repeat(groups);
                expected.extend_from_slice(tail);
                assert_eq!(
                    decode(&STANDARD.encode_to_string(&expected)),
                    Some(expected)
                );
            }
        }
    }

    #[test]
    fn padding_before_final_chunk_is_rejected() {
        let prefix = "Zm9v".repeat(ASCII_CHUNK / 4 - 1);
        for tail in ["Zg==", "Zm8="] {
            assert_eq!(decode(&format!("{prefix}{tail}Zm9v")), None);
        }
    }

    #[test]
    fn late_non_ascii_leaves_destination_untouched() {
        let mut input = vec![0x41; ASCII_CHUNK + 4];
        input[ASCII_CHUNK] = 0x141;
        let mut output = vec![0xa5; input.len() / 4 * 3];
        assert_eq!(decode_utf16(&input, &mut output), None);
        assert!(output.iter().all(|&byte| byte == 0xa5));
    }
}
