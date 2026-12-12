# QuietShare tab-frame decoder

One synchronous C ABI decodes the standard padded base64 returned by WebView2 CDP. C++ owns the UTF-16 input and output buffers. The Rust decoder validates its bounded ABI inputs and uses base64-simd with runtime CPU detection. Noncanonical input returns zero, allowing the C++ bridge to preserve the original WinCrypt behavior.

The crate is linked statically into QuietShare. End users need neither Rust nor another DLL. Developers build with Rust 1.87 or later using the x86_64-pc-windows-gnu toolchain and MinGW-w64. Cargo.lock pins the three dependencies. The build never enables target-cpu=native.

From the repository root in PowerShell:

```powershell
.\prepare-rust.ps1 -Check
.\tests\run-tab-decoder.ps1
.\build.ps1
```

The checks run rustfmt, Clippy with warnings as errors, Rust boundary tests and the native legacy-versus-Rust comparison. The native comparison includes JSON field scanning, allocations, UTF-16 narrowing and C ABI overhead, plus a one-pass WinCrypt alternative. Its seeded cases preserve exact bytes for padding, whitespace, malformed input, non-ASCII input and the 12 MiB transport bound.

The rust-anything 1.5.1 C analyzer found no bridgeable export in `src/TabDecoder.h`. Its generated gate requires a manifest that this handwritten Rust static library does not use. Cargo and the native checks above verify this implementation independently.

The caller passes initialized, non-overlapping buffers. Only a positive return value identifies valid output bytes. On a zero return, discard all output, even if earlier blocks decoded successfully. The C++ bridge then tries WinCrypt on the full input.

This optimization applies to tabs inside QuietShare. External Edge windows use Windows Graphics Capture and D3D. The selected source, generation checks, privacy gates, screenshot cadence and JPEG decoder are unchanged.

In v0.26.3, UTF-16 narrowing reuses one 16 KiB ASCII array on the stack per call. Earlier versions allocated a temporary heap buffer for the entire encoded payload, up to 12 MiB. Blocks end on complete base64 groups of four characters. Padding is valid only at the end of the entire payload. The decoder keeps its existing C ABI, dependencies and WinCrypt fallback. The 16 KiB limit applies only to ASCII scratch space. C++ still owns the input and decoded output buffers.

Từ v0.26.3, bộ giải mã Rust dùng lại một mảng ASCII 16 KiB trên ngăn xếp cho mỗi lần gọi. Trước đây, vùng nhớ tạm chứa toàn bộ chuỗi mã hóa, tối đa 12 MiB. Mỗi khối kết thúc ở ranh giới nhóm bốn ký tự base64. Dấu đệm chỉ hợp lệ ở cuối toàn bộ chuỗi. C ABI, thư viện phụ thuộc và cơ chế dự phòng WinCrypt được giữ nguyên. Mức 16 KiB chỉ tính bộ đệm ASCII tạm. C++ vẫn quản lý dữ liệu vào và đầu ra đã giải mã.
