🚗 Điều khiển xe Robot bằng ESP32 và Bluetooth
📌 Giới thiệu
Dự án này xây dựng một hệ thống xe robot điều khiển từ xa sử dụng ESP32 kết hợp với Bluetooth. Xe có thể nhận lệnh từ điện thoại thông qua ứng dụng Bluetooth, sau đó vi điều khiển xử lý và điều khiển động cơ DC qua mạch cầu H (L298N).
Hệ thống sử dụng FreeRTOS để quản lý đa nhiệm, giúp việc nhận lệnh – xử lý – điều khiển động cơ hoạt động song song và ổn định.
⚙️ Chức năng chính
-Nhận lệnh từ điện thoại qua Bluetooth (tiến, lùi, rẽ trái, rẽ phải, dừng).
-Xử lý lệnh bằng FreeRTOS Queue để tránh xung đột dữ liệu.
-Điều khiển động cơ DC qua mạch L298N.
-Có thể dễ dàng mở rộng thêm chức năng (cảm biến, Wi-Fi, camera, v.v.).
🛠️ Công nghệ và phần cứng
-Vi điều khiển: ESP32
-Ngôn ngữ: Arduino C/C++
-Hệ điều hành thời gian thực: FreeRTOS
-Mạch điều khiển động cơ: L298N
-Giao tiếp không dây: Bluetooth
🔧 Cấu trúc phần mềm
-TaskBluetooth: Nhận dữ liệu Bluetooth.
-TaskProcessCommand: Xử lý lệnh và đưa vào biến toàn cục.
-TaskMotorControl: Điều khiển động cơ theo lệnh nhận được.
🚀 Cách hoạt động
-Điện thoại gửi lệnh (U, D, L, R, S) đến ESP32 qua Bluetooth.
-ESP32 nhận dữ liệu và đưa vào hàng đợi (Queue).
-Lệnh được xử lý và chuyển đến TaskMotorControl.
-Động cơ DC được điều khiển tương ứng:
U: Tiến
D: Lùi
L: Rẽ trái
R: Rẽ phải
S: Dừng