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

The rust-anything CLI does not parse this C++/COM unit into a usable bridge. Its C analyzer reports parse errors and exports no functions for Browser.h. The native C ABI and runnable checks above supply the port's characterization, comparison, benchmark and release checks. No generated CLI gate result is claimed.

This optimization applies to tabs inside QuietShare. External Edge window sharing remains on the existing Windows Graphics Capture and D3D path. The selected source, generation checks, privacy gates, screenshot cadence and JPEG decoder are unchanged. The bounded Rust UTF-16 conversion uses a temporary ASCII buffer, at most 12 MiB, which is released after each call.
