# Privacy and projection / Quyền riêng tư và trình chiếu

[Overview](../README.md) · [Troubleshooting](TROUBLESHOOTING.md)

[Giới thiệu](../README.md) · [Xử lý sự cố](TROUBLESHOOTING.md)

## Set up Smart Mirror / Thiết lập Smart Mirror

1. In Windows, select **Win+P > Extend**. Keep the entire QuietShare controller on the source display.

   Trong Windows, chọn **Win+P > Extend**. Giữ toàn bộ cửa sổ QuietShare trên màn hình nguồn.

2. Open **Settings > Projection**. Select distinct source/destination displays on the same GPU.

   Mở **Cài đặt > Trình chiếu**. Chọn nguồn/đích khác nhau trên cùng GPU.

   Use the role and resolution labels to identify displays. A display number alone does not identify the primary display.

   Dùng nhãn vai trò và độ phân giải để nhận diện màn hình. Số thứ tự không nhất thiết là màn hình chính.

3. Select **Verify WGC (F9)**, then **Choose source (F10)**. Confirm one source with **Share**. Confirm the audience output with harmless sample content in the exact meeting/capture setup you will use.

   Chọn **Kiểm tra WGC (F9)**, rồi **Chọn nguồn (F10)**. Xác nhận một nguồn bằng **Chia sẻ**. Dùng nội dung mẫu không nhạy cảm để kiểm tra phía người xem trong đúng phần mềm họp/capture sắp dùng.

4. Use **Stop/F10** to end projection, or **F8** to mask private content and stop projection and scrolling. A fresh start is required to project again.

   Dùng **Dừng/F10** để kết thúc, hoặc **F8** để che nội dung riêng và dừng cả chiếu lẫn cuộn. Cần chủ động bắt đầu lại để tiếp tục chiếu.

- While projecting, the controller stays within the verified source work area.
- During a **Screen, Window or Built-in tab** share with **Keep mouse on source** enabled, QuietShare applies a Windows cursor boundary and filters movement at the edges of the source, including when another app has focus. It checks the current physical position to correct escapes. It does not store or transmit mouse positions, intercept clicks or block scrolling. Releasing the mouse, stopping or losing projection removes the filter. For a window or built-in tab, the source is the display containing the QuietShare controls.
- You can minimize the QuietShare controller. If you minimize the external window being shared, QuietShare requests a Windows alert and tries to restore only that window. Stop sharing first if you want it to stay minimized.
- QuietShare does not change Windows display mode or automatically move the private window to the audience display.

- Trong khi chiếu, cửa sổ điều khiển được giữ trong vùng làm việc nguồn đã xác minh.
- Trong phiên chia sẻ **Màn hình, Cửa sổ hoặc Tab nội bộ** có bật **Giữ chuột ở màn nguồn**, QuietShare đặt giới hạn của Windows và lọc chuyển động vượt mép màn nguồn, kể cả khi bạn đang dùng ứng dụng khác. Ứng dụng kiểm tra vị trí hiện tại để đưa con trỏ về mép nếu đã đi quá. QuietShare không lưu hay gửi tọa độ chuột, không chặn thao tác bấm và cuộn. Bộ lọc được gỡ khi bạn thả chuột, dừng hoặc mất phiên chiếu. Khi chia sẻ cửa sổ hoặc tab nội bộ, màn nguồn là màn có bảng điều khiển QuietShare.
- Bạn có thể thu nhỏ cửa sổ điều khiển QuietShare. Nếu bạn thu nhỏ cửa sổ ứng dụng đang chia sẻ, QuietShare sẽ phát âm báo Windows và thử khôi phục đúng cửa sổ đó. Hãy bấm **Dừng** trước nếu muốn giữ cửa sổ ở trạng thái thu nhỏ.
- QuietShare không đổi chế độ màn hình Windows hoặc tự chuyển cửa sổ riêng sang màn hình khán giả.

During recovery, the outgoing picture and preview go black. Edge and other Chromium windows may come to the front so the page can resume rendering. QuietShare keeps checking the original window, process and thread. It never substitutes the desktop or another window. A window hidden by Windows on another virtual desktop stays there. Return to that desktop to continue. Closing the source or failing a safety check ends the session.

Khi khôi phục, đầu ra và khung xem trước tạm chuyển sang màu đen. Edge và các cửa sổ dùng Chromium có thể hiện lên phía trước để trang tiếp tục chạy. QuietShare vẫn kiểm tra đúng cửa sổ, tiến trình và luồng đã chọn, không tự chuyển sang chia sẻ cả màn hình hoặc cửa sổ khác. Nếu Windows ẩn cửa sổ trên màn hình nền ảo khác, hãy quay lại màn hình nền đó để chiếu tiếp. Đóng nguồn hoặc mất điều kiện bảo vệ sẽ kết thúc phiên.

## Understand the status / Hiểu đúng trạng thái

- **Windows accepted capture exclusion:** Windows read back the requested exclusion for the private window.
- This does not prove what a remote audience, capture card, meeting app or physical projector receives.
- **Viewer/physical receiver unverified:** remains a separate status until you inspect that output yourself.

- **Windows đã nhận loại trừ capture:** Windows đọc lại đúng loại trừ được yêu cầu cho cửa sổ riêng.
- Điều này không chứng minh hình ảnh mà người xem từ xa, capture card, phần mềm họp hoặc máy chiếu nhận được.
- **Người xem/đầu nhận vật lý chưa được xác minh:** là trạng thái riêng và cần bạn tự quan sát đầu ra đó.

Protection relies on Windows/DWM, Windows Graphics Capture, driver behavior and the verified display topology. It is not a guarantee against every capture path, operating-system/driver failure or an external camera photographing the screen.

Bảo vệ phụ thuộc Windows/DWM, Windows Graphics Capture, trình điều khiển và cấu hình màn hình đã xác minh. Đây không phải bảo đảm cho mọi đường capture, lỗi hệ điều hành/trình điều khiển hoặc máy ảnh bên ngoài quay màn hình.

## Safety stops and recovery / Dừng bảo vệ và khôi phục

- **Duplicate locks private content.**
- Loss of exclusion, invalid topology, capture/device failure, suspend or an unsafe private surface stops projection and locks content.
- Output never resumes automatically after a safety stop.

- **Duplicate khóa nội dung riêng.**
- Mất loại trừ, cấu hình màn hình không hợp lệ, lỗi capture/thiết bị, suspend hoặc vùng riêng không còn an toàn sẽ dừng chiếu và khóa nội dung.
- Ứng dụng không tự chiếu lại sau khi dừng bảo vệ.

An unexpected stop changes the title/status and may flash the taskbar and play a Windows alert. It does not take focus or restore the minimized QuietShare controller.

1. Inspect **Settings > Projection**.
2. Return to a valid Extend setup. Returning from Duplicate to Extend reselects distinct source/destination displays where available.
3. Verify WGC again.
4. Explicitly start a new session.

A healthy active-session WGC check does not by itself end the session.

Khi dừng ngoài dự kiến, tiêu đề/trạng thái đổi và có thể nháy taskbar, phát âm báo Windows. Ứng dụng không giành focus hoặc mở lại cửa sổ điều khiển QuietShare đang thu nhỏ.

1. Xem **Cài đặt > Trình chiếu**.
2. Trở về Extend hợp lệ. Khi đổi Duplicate về Extend, ứng dụng chọn lại nguồn/đích khác nhau nếu có.
3. Kiểm tra WGC lại.
4. Chủ động bắt đầu phiên mới.

Kiểm tra WGC trong phiên khỏe mạnh không tự kết thúc phiên.

## Local storage / Dữ liệu cục bộ

- **Scripts, recent-file history and saved presentation sets:** encrypted with Windows DPAPI for the local user. Sets include script snapshots, file paths and reading positions. Restoring a set keeps one encrypted copy of the previous script. Clearing recent history does not delete saved sets.
- **Preferences, layout and optional window size:** stored locally.
- **File drafts:** stay in memory until explicitly saved. Imported file content is not autosaved over the script.
- **Clear history:** removes entries and pins without deleting original files.
- **Meeting recordings and transcripts:** are written locally under the folder selected in **Settings > Meetings** only after recording is enabled. WAV + transcript keeps the capture. Transcript only removes the temporary WAV after a successful save. The recorder uses Windows playback, no microphone, and stops when QuietShare closes. The optional Whisper runtime or installed Windows Speech API processes audio locally. Audio and transcripts are not uploaded.

- **Lời nhắc, lịch sử file và bộ thuyết trình:** được Windows DPAPI mã hóa cho người dùng cục bộ. Bộ chứa bản chụp lời nhắc, đường dẫn và vị trí đọc. Mở bộ giữ một bản dự phòng mã hóa của lời nhắc trước đó. Xóa lịch sử gần đây không xóa bộ đã lưu.
- **Cấu hình, bố cục và kích thước cửa sổ tùy chọn:** được lưu trên máy.
- **Bản sửa file:** giữ trong bộ nhớ đến khi chủ động lưu. Nội dung file đã mở không tự ghi đè lời nhắc.
- **Xóa lịch sử:** xóa mục và ghim mà không xóa file gốc.
- **Bản ghi và transcript cuộc họp:** được lưu cục bộ trong thư mục tại **Cài đặt > Cuộc họp** sau khi bật nút ghi. WAV + nội dung giữ bản ghi. Chỉ nội dung xóa WAV tạm sau khi lưu thành công. Bộ ghi lấy âm thanh Windows, không mở micro và dừng khi QuietShare đóng. Whisper tùy chọn hoặc Windows Speech API đã cài xử lý cục bộ. QuietShare không tải âm thanh hoặc transcript lên mạng.

- The optional browser uses a separate local WebView2 profile for site data, including cookies/sign-ins and saved shortcuts.
- These records do not imply the script's DPAPI storage format.
- Browsing contacts websites you open and Google when you submit search terms.
- File readers need neither the browser engine nor a network connection.

- Trình duyệt tùy chọn dùng hồ sơ WebView2 riêng trên máy cho dữ liệu website, gồm cookie/đăng nhập và lối tắt.
- Những dữ liệu này không mặc nhiên dùng định dạng DPAPI của lời nhắc.
- Trình duyệt kết nối website bạn mở và Google khi gửi từ khóa tìm kiếm.
- Trình đọc file không cần engine trình duyệt hoặc kết nối mạng.

- One local diagnostic record retains the latest failed projection start, verification failure or unexpected stop.
- It includes the handbook code, phase, time and technical state. See the [sharing handbook](BOOK.md).
- It excludes screenshots, file contents, URLs and display names.
- Review diagnostic files before sharing.

- Một bản ghi chẩn đoán cục bộ giữ lần khởi động chiếu thất bại, xác minh thất bại hoặc dừng ngoài dự kiến gần nhất.
- Bản ghi có mã trong book, giai đoạn, thời gian và trạng thái kỹ thuật. Xem [cuốn book](BOOK.md).
- Bản ghi không chứa ảnh màn hình, nội dung file, URL hoặc tên màn hình.
- Xem lại tệp chẩn đoán trước khi chia sẻ.

## Software update checks / Kiểm tra cập nhật phần mềm

From v0.26.0, QuietShare requests public release metadata from GitHub at startup and every 6 hours. Manual **Check for updates** uses the same endpoint. This sends ordinary HTTPS request information, not notes, document text, browsing URLs or page contents. Downloading and installing require your button selections. The updater downloads the official setup directly, checks its SHA-256 against GitHub release metadata, then waits for QuietShare to close before replacing application files. Installed and portable updates preserve the local user profile.

Từ v0.26.0, QuietShare lấy thông tin phát hành công khai từ GitHub khi mở và mỗi 6 giờ. Nút **Kiểm tra cập nhật** dùng cùng địa chỉ. Yêu cầu gửi thông tin HTTPS thông thường, không gửi lời nhắc, chữ tài liệu, URL đang duyệt hoặc nội dung trang. Bạn chủ động bấm tải và cài. Updater tải bộ cài chính thức trực tiếp, đối chiếu SHA-256 trong dữ liệu GitHub rồi đợi QuietShare đóng trước khi thay tệp ứng dụng. Cập nhật bản cài và portable giữ hồ sơ người dùng cục bộ.

## Browser permissions / Quyền trình duyệt

- Camera and microphone are off by default.
- Enabling one permits a native grant only for the visible, capture-verified HTTPS tab and requests matching its top-level origin.
- Windows device permissions still apply.
- Website grants are not persisted. Revoking a grant may reload the tab to stop device streams.

- Camera và micro mặc định tắt.
- Khi bật, quyền native chỉ được cấp cho tab HTTPS đang hiện, đã xác minh capture và yêu cầu cùng origin với trang chính.
- Quyền thiết bị Windows vẫn áp dụng.
- Quyền website không được lưu. Thu hồi có thể tải lại tab để dừng luồng thiết bị.

- Automatic clipboard reads are denied.
- Explicit raster-image paste into compatible web editors is allowed.
- QuietShare blocks websites from launching downloads, web file pickers, file drops and screen sharing. See the [user guide](USER_GUIDE.md).

- Đọc clipboard tự động bị từ chối.
- Cho phép người dùng chủ động dán ảnh raster vào ô nhập web tương thích.
- QuietShare chặn các yêu cầu tải xuống, chọn tệp, thả tệp và chia sẻ màn hình từ website. Xem [hướng dẫn sử dụng](USER_GUIDE.md).

## Outgoing preview / Xem trước luồng đang gửi

- The private preview reuses the outgoing GPU image at up to 10 FPS. Window sharing captures the selected window. Web tab sharing reads only the confirmed QuietShare tab and holds its frames in memory. The preview creates no separate capture session or image file.
- Hidden preview does no rendering work. A stop or new verification clears the old image. The preview does not certify physical receivers or meeting participants.

- Khung xem trước riêng dùng lại ảnh GPU của luồng chiếu với tối đa 10 FPS. Chế độ Ứng dụng thu hình cửa sổ đã chọn. Chế độ Tab web đọc khung hình từ tab đã xác nhận và giữ chúng trong RAM. Xem trước không tạo nguồn thu riêng hoặc lưu ảnh.
- Khi ẩn, khung không dựng hình. Dừng chiếu hoặc xác minh mới sẽ xóa hình cũ. Khung không xác minh đầu nhận vật lý hay máy của người dự họp.

Window fullscreen recovery stays attached to the originally confirmed window handle. A brief pause or blank frame during recovery does not grant whole-screen capture. A new presentation window requires explicit source selection, and privacy or display failures still stop output.

Phục hồi toàn màn hình giữ đúng mã cửa sổ đã xác nhận ban đầu. Việc tạm đứng hoặc trống hình khi phục hồi không cho phép thu cả màn hình. Cửa sổ trình chiếu mới cần được chọn nguồn rõ ràng. lỗi riêng tư hoặc màn hình vẫn dừng đầu ra.

External-window new-frame notifications only schedule work. Fresh privacy, display-affinity and selected-window identity checks still run on the owner thread before presentation. The 250 ms watchdog keeps validation and static-frame recovery active between notifications.

Thông báo khung hình mới của cửa sổ ngoài chỉ lên lịch xử lý. Kiểm tra mới về bảo vệ, loại trừ capture và danh tính cửa sổ đã chọn vẫn chạy trên luồng sở hữu trước khi gửi hình. Bộ kiểm tra dự phòng 250 ms duy trì xác minh và phục hồi hình tĩnh giữa các thông báo.

## Reading and meeting data / Dữ liệu đọc và cuộc họp

- PDF bookmarks, script-page links and the editable notebook use Windows DPAPI for the local user. Import retains one encrypted prior notebook. Exported TXT/VTT/Markdown and WAV files are ordinary local files.
- Installing optional recognition contacts the pinned GitHub release and Hugging Face model host. This only downloads runtime/model assets and checks SHA256. It does not upload audio, notes or meeting credentials. Offline recognition needs no connection after installation.
- Dấu trang PDF, liên kết lời nhắc-trang và sổ sửa được dùng Windows DPAPI cho tài khoản cục bộ. Nhập giữ một bản sổ cũ mã hóa. TXT/VTT/Markdown xuất và WAV là file cục bộ đọc bình thường.
- Cài nhận dạng tùy chọn kết nối bản phát hành GitHub và máy chủ mô hình Hugging Face đã ghim. Chỉ tải bộ chạy/mô hình và kiểm tra SHA256. Không gửi âm thanh, ghi chép hoặc thông tin đăng nhập họp. Sau cài, nhận dạng offline không cần mạng.

Usage profiles are DPAPI-encrypted in workspace-profiles.dpapi. The fixed browser-fault.dat record stores process type, time, count and numeric reason/exit only. Diagnostics copying is explicit.

Hồ sơ sử dụng được DPAPI mã hóa trong workspace-profiles.dpapi. browser-fault.dat chỉ giữ loại tiến trình, thời gian, số sự kiện và reason/exit dạng số. Chỉ sao chép chẩn đoán khi chủ động chọn.

## Fixed-field diagnostic history / Lịch sử chẩn đoán trường cố định

The local `error-history.dat` keeps at most 100 mapped events (7,612 bytes). It contains UTC, version, fixed QS codes, phases and numeric results only. Explicit JSON export also includes Windows build, current display/protection flags, resource mode, tab counts and private-memory measurements with completeness flags. No notes, paths, URLs, tab titles, audio, screenshots or screen identifiers are included. QuietShare does not upload these files. Default exports use Downloads / QuietShare-Diagnostics. The chosen folder preference is encrypted with Windows DPAPI.

File cục bộ `error-history.dat` giữ tối đa 100 sự kiện có mã (7.612 byte). Chỉ có UTC, phiên bản, mã QS cố định, giai đoạn và kết quả dạng số. JSON do bạn chủ động xuất thêm bản Windows, cờ màn hình/bảo vệ hiện tại, chế độ tài nguyên, số tab và bộ nhớ riêng kèm cờ đo đầy đủ. Không chứa lời nhắc, đường dẫn, URL, tên tab, âm thanh, ảnh chụp hoặc định danh màn hình. QuietShare không tải các file này lên mạng. Mặc định xuất vào Downloads / QuietShare-Diagnostics. Lựa chọn thư mục được mã hóa bằng Windows DPAPI.

Manual background-tab deep sleep discards eligible running pages after confirmation. Addresses, titles and zoom remain in memory for this session. Reopening reloads and verifies the page. Unsent forms, scroll and page navigation history may be lost. Active, audible and microphone/camera-granted tabs are retained.

Nghỉ sâu tab nền bỏ trang đang chạy đủ điều kiện sau khi xác nhận. Địa chỉ, tiêu đề và zoom giữ trong RAM của phiên. Mở lại sẽ tải và xác minh trang. Ô nhập chưa gửi, vị trí cuộn và lịch sử điều hướng có thể mất. Tab đang xem, phát âm thanh hoặc được cấp micro/camera được giữ.

New error events also retain numeric committed/physical-memory totals and available amounts at failure time. Existing v0.23.0 records have unknown memory fields. No process lists or memory dumps are collected. Memory pressure uses the supported WebView2 target-level API and leaves Windows paging settings unchanged.

Sự kiện lỗi mới còn giữ tổng và phần trống bộ nhớ cam kết/RAM vật lý tại lúc lỗi, dưới dạng số. Mục v0.23.0 cũ chưa có các trường bộ nhớ. Không thu danh sách tiến trình hoặc bản dump bộ nhớ. Áp lực bộ nhớ dùng API mức bộ nhớ WebView2 có hỗ trợ, giữ nguyên thiết lập pagefile Windows.
