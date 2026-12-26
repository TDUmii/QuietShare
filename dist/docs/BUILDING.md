# Build from source / Biên dịch từ mã nguồn

QuietShare is a native C++17 Windows x64 application with a statically linked Rust decoder for internal-tab base64 images. End users can use the [prebuilt releases](https://github.com/TDUmii/QuietShare/releases/latest) without installing Rust or a Rust DLL.

- Development requires Windows, Python 3, a compatible MinGW-w64 toolchain and Rust 1.87 or later using the `x86_64-pc-windows-gnu` toolchain.
- The existing build uses GCC 13.1.0.
- Dependency bootstrap needs internet and checks pinned hashes.

QuietShare là ứng dụng Windows x64 viết bằng C++17 native, liên kết tĩnh bộ giải mã Rust cho ảnh base64 của tab nội bộ. Người dùng tải [bản dựng sẵn](https://github.com/TDUmii/QuietShare/releases/latest) không cần cài Rust hoặc DLL Rust riêng.

- Phát triển cần Windows, Python 3, MinGW-w64 tương thích và Rust từ 1.87 với toolchain `x86_64-pc-windows-gnu`.
- Quy trình hiện tại dùng GCC 13.1.0.
- Chuẩn bị thư viện cần mạng và kiểm tra hash đã ghim.

## Build and validate / Dựng và kiểm tra

Use a Git checkout with release tags. From the repository root in PowerShell, set the compiler folder to your installation, then run:

Dùng bản Git checkout có các tag phát hành. Tại thư mục gốc dự án trong PowerShell, sửa đường dẫn compiler theo máy rồi chạy:

```powershell
rustup toolchain install stable-x86_64-pc-windows-gnu --component rustfmt --component clippy
$env:RUSTUP_TOOLCHAIN = 'stable-x86_64-pc-windows-gnu'
.\prepare-rust.ps1 -Check
.\build.ps1 -CompilerRoot 'C:\path\to\mingw64\bin'
.\tests\run-all.ps1 -CompilerRoot 'C:\path\to\mingw64\bin'
python -B tests\docs_regression.py
.\package.ps1
python -B tests\portable_regression.py
```

- The build produces the application, installer and a separate QA executable.
- `prepare-rust.ps1 -Check` runs formatting, Clippy with warnings as errors, Rust tests and the locked release build. `build.ps1` also builds the static decoder. `tests/run-tab-decoder.ps1` compares native outputs and performance against the legacy Windows decoder.
- GUI checks run sequentially against owned processes and isolated profiles.
- The right-edge regression sends 8,268 proposed moves to the real callback on a private message thread. It simulates both a focus change before the next frame and a false successful clip readback. The separate native check also verifies Windows hook installation, pointer readback and removal.
- After the mirror suite, run `artifacts\qa-mirror\mirror-cursor-guard-regression.exe --stress` to replay 400,000 right-edge crossings across 20,000 simulated layouts. The same run checks valid moves, wheel events, resets and cleanup without moving the physical pointer.
- The screen cursor suite uses synthetic desktop layouts and intercepted clip calls. It also starts real WGC capture and an off-desktop test projector without changing your display configuration. For a separate Windows readback check, run `artifacts\qa-mirror\mirror-cursor-guard-regression.exe --native` after the suite. It briefly excludes one pixel at the far edge, immediately releases it and sends no mouse input. It declines to run if another clip is in effect.
- On a single-display desktop, run `tests\run-cursor-ui.ps1` after building for the optional UI checks. The separate test executable uses an off-desktop target and simulated mouse restrictions. It checks the live buttons and status in both languages at five window sizes, plus F8, source changes and read-only settings.
- Optionally run `python -B tests/edge_window_guard_integration.py` after the native mirror tests on a Windows machine with Microsoft Edge. It uses a local test page in isolated profiles. It checks outgoing pixels and alert requests without sending global keystrokes or playing a sound.
- Packaging requires current validation evidence and creates the portable ZIP.
- Test reports and profiles remain in ignored local build/artifact folders, outside release payloads.

- Quy trình tạo ứng dụng, bộ cài và EXE QA riêng.
- `prepare-rust.ps1 -Check` chạy định dạng, Clippy coi cảnh báo là lỗi, kiểm thử Rust và build release theo tệp khóa. `build.ps1` cũng dựng bộ giải mã tĩnh. `tests/run-tab-decoder.ps1` so đầu ra và hiệu năng native với bộ giải mã Windows cũ.
- Kiểm tra GUI chạy tuần tự trên tiến trình tự tạo và hồ sơ tách biệt.
- Bài kiểm tra mép phải gửi 8.268 chuyển động mô phỏng tới bộ xử lý thật qua luồng riêng. Bài thử bao gồm đổi ứng dụng trước khung hình kế tiếp và trường hợp Windows báo đúng giới hạn khi con trỏ đã lọt ra ngoài. Phép thử Windows riêng còn kiểm tra cài và gỡ bộ lọc cùng vị trí thật của chuột.
- Sau khi chạy bộ kiểm tra trình chiếu, chạy `artifacts\qa-mirror\mirror-cursor-guard-regression.exe --stress` để thử 400.000 lượt vượt mép phải trên 20.000 bố cục mô phỏng. Bài thử kiểm tra cả di chuyển hợp lệ, cuộn, mất giới hạn và nhả chuột mà không di chuyển con trỏ thật.
- Bộ kiểm tra giữ chuột mô phỏng bố cục màn hình và lệnh giới hạn chuột. Nó còn chạy WGC thật với màn đích thử nghiệm ngoài vùng hiển thị, giữ nguyên cấu hình Windows. Để kiểm tra riêng Windows, chạy `artifacts\qa-mirror\mirror-cursor-guard-regression.exe --native` sau bộ kiểm tra. Lệnh thu hẹp một pixel ở mép xa chuột rồi nhả ngay, không gửi thao tác chuột. Lệnh bỏ qua nếu chuột đang bị giới hạn.
- Trên máy một màn hình, chạy thêm `tests\run-cursor-ui.ps1` sau khi dựng. Bản thử riêng dùng màn đích ngoài vùng hiển thị và mô phỏng giới hạn chuột. Bài thử kiểm tra nút và trạng thái đang chiếu ở năm kích thước cửa sổ, hai ngôn ngữ, F8, đổi nguồn và thiết lập chỉ đọc.
- Sau khi chạy kiểm tra trình chiếu native trên máy có Microsoft Edge, có thể chạy thêm `python -B tests/edge_window_guard_integration.py`. Bài kiểm tra dùng trang cục bộ trong hồ sơ riêng để kiểm tra hình đầu ra và yêu cầu phát âm báo, không gửi phím toàn hệ thống hoặc phát tiếng thật.
- Đóng gói yêu cầu bằng chứng kiểm tra còn khớp và tạo ZIP portable.
- Báo cáo/hồ sơ kiểm thử giữ trong thư mục build/artifact cục bộ được bỏ qua, không đưa vào bản phát hành.

## Regenerate the PDF manuals / Tạo lại sách PDF

The English and Vietnamese manuals are maintained separately. PDF generation is an optional documentation task.

Hai quyển hướng dẫn tiếng Anh và tiếng Việt có nguồn riêng. Tạo PDF là bước tùy chọn khi biên soạn tài liệu.

1. Update [USER_MANUAL_EN.md](USER_MANUAL_EN.md) and [USER_MANUAL_VI.md](USER_MANUAL_VI.md).
2. Install the pinned documentation dependencies, generate the PDFs and run the manual checks:

   Cập nhật [USER_MANUAL_EN.md](USER_MANUAL_EN.md) và [USER_MANUAL_VI.md](USER_MANUAL_VI.md). Cài các thư viện tài liệu đã ghim phiên bản, tạo PDF rồi kiểm tra:

```powershell
python -m pip install -r tools/requirements-manuals.txt
python tools/build_manuals.py
python tests/manuals_regression.py
```

- The renderer uses Arial, Arial Bold, Arial Italic and Consolas from the Windows fonts folder by default. Use `--font-dir` to select another folder containing those fonts.
- Fonts are not copied into the repository.
- Poppler is needed only for rendering PDF pages during visual QA. It is not an application dependency.

- Trình tạo PDF mặc định dùng Arial, Arial Bold, Arial Italic và Consolas trong thư mục font Windows. Dùng `--font-dir` để chọn thư mục khác chứa các font này.
- Font không được chép vào kho mã nguồn.
- Poppler chỉ cần khi dựng ảnh trang PDF để kiểm tra bố cục. Ứng dụng không phụ thuộc Poppler.

## Scope of verification / Phạm vi kiểm chứng

Automated WGC and renderer checks do not establish what a physical receiver or meeting app displays. Validate the actual audience output separately before presenting. Do not describe synthetic monitor checks as physical Duplicate/Extend validation.

Kiểm tra WGC và renderer tự động không xác lập hình ảnh ở đầu nhận vật lý hoặc phần mềm họp. Cần kiểm tra riêng đầu ra thực tế trước buổi trình bày. Không coi kiểm tra màn hình mô phỏng là xác minh Duplicate/Extend vật lý.

- Use concise English commit messages when contributing.
- Keep runtime files and current guides in the portable archive.
- Keep the installer, development records and validation data outside that archive.

- Dùng commit message ngắn gọn bằng tiếng Anh khi đóng góp.
- Gói portable chỉ giữ thành phần chạy và hướng dẫn hiện tại.
- Để bộ cài, tư liệu phát triển và dữ liệu kiểm thử bên ngoài gói portable.

## Refresh Project Status / Cập nhật thống kê

1. Install Git and the GitHub CLI. Authenticate for this repository.
2. Run `python tools/update_readme_status.py` from the repository root.
3. Review and commit the refreshed SVG with the README.

The SVG records 30 days of main-branch commits and GitHub issues/PRs opened, using Vietnam time (UTC+07). It includes its source commit and update time. Viewing the image does not refresh its data.

1. Cài Git và GitHub CLI. Đăng nhập và cấp quyền đọc repo.
2. Chạy `python tools/update_readme_status.py` tại thư mục gốc.
3. Xem lại và commit SVG đã cập nhật cùng README.

SVG ghi commit nhánh main và issue/PR được mở trong 30 ngày, theo giờ Việt Nam (UTC+07). Hình có commit nguồn và thời điểm cập nhật. Mở xem hình không cập nhật dữ liệu.

## Browser resource measurements / Đo tài nguyên trình duyệt

For a bounded local browser resource workload, run `python -B tests/browser_resource_benchmark.py --check --deep-sleep --output artifacts/browser-resource-regression.json`. The shipping EXE uses real WGC verification and an isolated profile. No personal tabs are inspected. CPU is reported as percent of one logical core. Private bytes measure committed process memory, while summed working sets can include shared pages. Neither metric measures GPU memory. Compare the same script, host and workload across binaries. A synthetic feed is not an authenticated Threads benchmark.

Đo trình duyệt cục bộ bằng lệnh trên. Bản chạy dùng WGC thực và hồ sơ riêng, không đọc tab cá nhân. CPU tính theo một lõi logic. Private bytes là bộ nhớ tiến trình đã cấp, tổng working set có thể đếm trùng trang dùng chung. Hai số này không đo bộ nhớ GPU. So cùng script, máy và dữ liệu giữa các bản. Feed giả lập không đại diện phiên Threads đã đăng nhập.

## Rust tab decoder measurements / Đo bộ giải mã tab Rust

v0.26.1 moves only base64 decoding of shared QuietShare browser-tab images into Rust. The C ABI receives caller-owned UTF-16 input and byte output buffers. Standard CDP payloads use `base64-simd`, with runtime CPU detection. Inputs outside that decoder's supported form retain the legacy Windows decoder. The Win32 interface, WebView2 lifecycle, JPEG decoder, external Edge WGC capture, privacy checks and GPU renderer stay in C++ and Windows components.

v0.26.1 chỉ chuyển giải mã base64 của ảnh tab trình duyệt QuietShare đang chia sẻ sang Rust. C ABI nhận bộ đệm đầu vào UTF-16 và đầu ra byte do phía gọi sở hữu. Dữ liệu CDP chuẩn dùng `base64-simd`, tự nhận khả năng CPU lúc chạy. Đầu vào ngoài dạng được hỗ trợ vẫn dùng bộ giải mã Windows cũ. Giao diện Win32, vòng đời WebView2, giải mã JPEG, capture WGC của Edge bên ngoài, kiểm tra bảo vệ và renderer GPU vẫn dùng C++ và thành phần Windows.

| Synthetic workload / Tải giả lập | Previous C++ / C++ trước | Rust path / Luồng Rust |
|---|---:|---:|
| 1080p base64 kernel, C ABI and caller allocations included / Bộ giải mã base64 1080p, gồm C ABI và cấp bộ đệm | 10.82 ms | 2.17 ms |
| 1080p base64 plus WIC JPEG decode / Base64 và giải mã JPEG WIC 1080p | 23.89 ms | 15.78 ms |
| 4K base64 plus WIC JPEG decode / Base64 và giải mã JPEG WIC 4K | 100.34 ms | 64.66 ms |

These are local median measurements over seven rounds using synthetic noisy images. They exclude CDP screenshot capture, GPU presentation and a physical receiver. The roughly fivefold kernel result is not an application-wide speedup or an FPS claim. Run the same workloads and toolchains when comparing another host.

Đây là trung vị bảy lượt đo cục bộ bằng ảnh nhiễu giả lập. Số đo không gồm CDP chụp ảnh, trình chiếu GPU hoặc đầu nhận vật lý. Kết quả bộ giải mã khoảng năm lần không phải mức tăng tốc toàn ứng dụng hay cam kết FPS. Dùng cùng tải và toolchain khi so trên máy khác.

### v0.26.3 compared with v0.26.2 / So sánh v0.26.3 với v0.26.2

The decoder reuses a 16 KiB stack buffer. It checks all UTF-16 units before writing and only allows padding in the last block. A separate allocation probe on six synthetic frame sizes counted one Rust heap allocation per call in v0.26.2 and zero in v0.26.3. The caller still owns both input and output. No extra DLL is required.

Bộ giải mã dùng lại vùng đệm 16 KiB trên ngăn xếp. Mọi ký tự UTF-16 đều được kiểm tra trước khi ghi. Chỉ khối cuối được có dấu đệm. Trên sáu mẫu ảnh, số lần cấp phát bộ nhớ động trong Rust giảm từ một xuống không cho mỗi lần gọi. Phía gọi vẫn giữ cả vùng đầu vào và đầu ra. Người dùng không cần cài DLL mới.

| Image / Ảnh | JSON + base64 (ms), 0.26.2 → 0.26.3 | With JPEG / Gồm JPEG (ms), 0.26.2 → 0.26.3 |
|---|---:|---:|
| Slide 1080p | 0.078 → 0.023 | 4.36 → 4.11 |
| Tiles / Ô màu 1080p | 0.300 → 0.102 | 6.99 → 7.03 |
| Noise / Nhiễu 1080p | 2.052 → 1.058 | 16.78 → 15.81 |
| Slide 4K | 0.330 → 0.111 | 14.99 → 15.00 |
| Tiles / Ô màu 4K | 2.043 → 1.030 | 26.43 → 25.58 |
| Noise / Nhiễu 4K | 11.511 → 8.901 | 74.14 → 69.51 |

These medians come from 11 alternating rounds in one optimized Windows test program linked to both decoder versions. The comparison includes the C++ bridge and excludes screen capture, GPU output and external Edge. The largest sample previously requested 6,647,376 temporary bytes in Rust. Total time with Windows JPEG decoding improved on four samples and rose by less than 0.6% on two. Run `tests/run-tab-decoder.ps1` for the current version's Rust checks, block boundary cases and comparisons with WinCrypt. That script uses the Windows decoder as its baseline.

Các số trên là trung vị 11 lượt chạy xen kẽ hai phiên bản trong cùng chương trình thử trên Windows. Phép đo gồm phần gọi từ C++, không gồm chụp màn hình, xuất hình qua GPU hay cửa sổ Edge ngoài. Mẫu lớn nhất trước đây cần cấp phát tạm 6.647.376 byte trong Rust. Khi tính cả giải mã JPEG của Windows, thời gian giảm trên bốn mẫu và tăng dưới 0,6% trên hai mẫu. Chạy `tests/run-tab-decoder.ps1` để kiểm tra Rust, các trường hợp biên và so sánh phiên bản hiện tại với bộ giải mã WinCrypt của Windows.

## External-window frame pacing / Nhịp capture cửa sổ ngoài

v0.26.2 keeps external Edge capture in native WGC and D3D. A free-threaded FrameArrived callback only posts a coalesced wake message. Frame retrieval, GPU work and fresh privacy/source-identity validation stay on the owning UI thread. A one-shot high-resolution waitable timer enforces the 15/30/60 FPS processing cap without catch-up bursts. A 250 ms watchdog validates and drains pending work, including missed notifications and static fullscreen resize recovery. Event or timer setup failure retains the existing 33/16/8 ms polling fallback. Screen capture also retains polling. These limits do not control WGC's producer, website memory or the actual display rate.

v0.26.2 giữ capture Edge bên ngoài bằng WGC và D3D native. Callback FrameArrived chạy tự do chỉ gửi thông báo đánh thức đã gom lại. Lấy khung hình, xử lý GPU và kiểm tra mới về bảo vệ/danh tính nguồn vẫn ở luồng giao diện sở hữu. Bộ chờ độ phân giải cao một lần giữ giới hạn xử lý 15/30/60 FPS, không chạy dồn để bù lượt chậm. Kiểm tra dự phòng 250 ms xác minh an toàn và lấy hình đang chờ, gồm thông báo bị mất hoặc phục hồi đổi kích thước toàn màn hình với slide đứng yên. Nếu không thiết lập được sự kiện hoặc bộ chờ, ứng dụng giữ cách hỏi định kỳ 33/16/8 ms. Capture màn hình cũng giữ cách hỏi định kỳ. Các giới hạn này không điều khiển bên tạo khung WGC, bộ nhớ website hay FPS thực trên màn hình.

Run the same native synthetic workload against the local v0.26.1 baseline and current sources, sequentially from the repository root. The baseline snapshot comes from the local release tag and does not change the working tree:

Chạy tuần tự cùng tải native giả lập với baseline v0.26.1 và mã hiện tại, tại thư mục gốc dự án. Snapshot baseline lấy từ tag phát hành cục bộ, không đổi cây làm việc:

```powershell
.\tests\run-edge-capture-benchmark.ps1 -CompilerRoot 'C:\path\to\mingw64\bin' -Label baseline -Baseline -Seconds 5
.\tests\run-edge-capture-benchmark.ps1 -CompilerRoot 'C:\path\to\mingw64\bin' -Label candidate -Seconds 5
```

The default workload creates its own animated/static external source, then resizes it fullscreen and restores it. For a separately opened synthetic Edge page, add `-SourceHwnd <decimal-HWND> -Seconds 30`. Add `-ExpectedRed` only when its center is the fixture's expected red color. Fullscreen/restore must be driven separately in that known source. The harness uses real WGC, the production GPU renderer and full controller Tick, with test-only primed verification on a single monitor. It reads sample pixels outside timing and waits for native messages without a busy polling loop. JSON reports and binary/source hashes stay under ignored `artifacts/qa-edge-capture-<label>` folders.

Tải mặc định tự tạo cửa sổ ngoài có chuyển động/đứng yên, rồi đổi sang toàn màn hình và khôi phục kích thước. Với trang Edge giả lập mở riêng, thêm `-SourceHwnd <HWND-thập-phân> -Seconds 30`. Chỉ thêm `-ExpectedRed` khi tâm trang có màu đỏ đúng mẫu. Điều khiển fullscreen/khôi phục riêng trên nguồn đã chọn đó. Harness dùng WGC thực, renderer GPU và Tick controller của ứng dụng. Trạng thái xác minh được chuẩn bị riêng cho kiểm thử trên một màn hình. Pixel mẫu được đọc ngoài khoảng đo, vòng chờ dùng thông báo native. JSON và mã băm giữ trong `artifacts/qa-edge-capture-<label>` bị bỏ qua.

On the 2026-12-11 single-monitor host, an isolated external Edge CSS animation measured normal throughput at 48.73 to 54.63 FPS with effectively equal process CPU, and fullscreen throughput at 48.69 to 52.00 FPS with CPU at 5.08% to 4.49% of one logical core. Fullscreen p95 frame interval slightly increased, 32.68 to 33.33 ms. The static synthetic phase reduced timer wakes from 256 to 16 and CPU from 3.51% to 0.78% over four seconds. A separate 30-second fullscreen/restore run presented 1620 frames with zero capture errors, a correct final pixel sample and over 20 seconds of capture after restore. These are local single A/B samples, excluding Edge's separate renderer/GPU process CPU. They do not establish physical receiver FPS/latency or authenticated Canva/Logiscool performance. WGC timestamps can refer to a future compositor refresh, so signed timestamp age is not display latency.

Trên máy một màn hình ngày 11/12/2026, hoạt ảnh CSS trong Edge riêng đo được 48,73 lên 54,63 FPS ở cửa sổ thường với CPU tiến trình gần như bằng nhau. Toàn màn hình từ 48,69 lên 52,00 FPS, CPU từ 5,08% xuống 4,49% một lõi logic. Khoảng frame p95 toàn màn hình hơi tăng, 32,68 lên 33,33 ms. Phase giả lập đứng yên giảm timer wake từ 256 xuống 16, CPU từ 3,51% xuống 0,78% trong bốn giây. Lượt fullscreen/khôi phục 30 giây riêng trình bày 1620 frame, không lỗi capture, pixel cuối đúng và tiếp tục capture hơn 20 giây sau khôi phục. Đây là từng cặp đo A/B cục bộ, không gồm CPU tiến trình renderer/GPU riêng của Edge. Chưa xác lập FPS/độ trễ đầu nhận vật lý hoặc hiệu năng Canva/Logiscool có đăng nhập. Timestamp WGC có thể nằm ở lần làm tươi compositor sắp tới, nên tuổi timestamp có dấu không phải độ trễ hiển thị.

## Optional speech runtime / Bộ nhận dạng tùy chọn

Build the separate CPU add-on with MinGW-w64 GCC 13.1.0, CMake and Ninja:

```powershell
python -B tools/prepare_speech.py --compiler-root "C:\path\to\mingw64\bin"
```

`tools/prepare_speech.py` pins the whisper.cpp source ZIP, toolchain flags, stripped EXE digest, licenses and deterministic add-on archive. `src/SpeechAssets.h` pins the shipped archive, CPU executable and official model revision/digests. Rebuilding with another toolchain requires an explicit reviewed pin update. Models stay outside Git and portable packages. The add-on is a separate release asset.

Tạo gói CPU riêng bằng lệnh trên. Script ghim ZIP mã nguồn whisper.cpp, cờ biên dịch, mã băm EXE đã bỏ symbol, giấy phép và ZIP kết quả. Header ghim bộ chạy và mô hình chính thức. Đổi toolchain cần duyệt và cập nhật mã băm. Mô hình không vào Git hoặc gói portable. Bộ nhận dạng là tài sản phát hành riêng.

Optional inference QA uses the English whisper.cpp JFK sample and one Vietnamese [Google FLEURS](https://huggingface.co/datasets/google/fleurs) validation clip (CC BY 4.0, vi_vn row 0). Keep attribution when sharing fixtures. The corpus/model files stay under ignored artifacts. Without them the lightweight process/cancellation checks still run and inference is marked not tested. A single clip is not a general accuracy benchmark.

Kiểm thử nhận dạng tùy chọn dùng mẫu Anh JFK whisper.cpp và một đoạn kiểm định tiếng Việt Google FLEURS (CC BY 4.0, vi_vn dòng 0). Giữ ghi nguồn khi chia sẻ mẫu. Dữ liệu và mô hình chỉ nằm trong artifacts bị bỏ qua. Nếu không có mẫu, vẫn chạy kiểm tra tiến trình/dừng và ghi rõ phần nhận dạng chưa thử. Một đoạn âm thanh không đại diện độ chính xác chung.
