# Nội dung báo cáo: Thiết kế dự án và FSM

> Bản thảo nội dung cho các mục 2.1, 2.2, 2.3, 3.4 và 3.5. Cần chuyển nội dung vào template môn học và cập nhật sơ đồ chân theo mạch thực tế trước khi xuất PDF.

## 2.1. Mục tiêu và yêu cầu hệ thống

Hệ thống điều khiển đèn giao thông hai tuyến trên STM32F103RB. Phần mềm phải cung cấp ba chế độ: tự động luân phiên hai tuyến, điều khiển bằng tay và chỉnh thời gian. Người vận hành chuyển chế độ bằng nút B1; LCD 16x2 hiển thị chế độ hoặc mục thời gian đang chỉnh.

Các yêu cầu an toàn gồm:

1. Không cho phép hai tuyến cùng bật đèn xanh.
2. Khi đổi chế độ hoặc đổi tuyến bằng tay, đưa hệ thống về trạng thái tất cả đèn đỏ và chờ khoảng đỏ an toàn trước khi cấp xanh.
3. Hủy timer cũ và khởi tạo timer của chế độ mới để sự kiện của chế độ trước không tác động lên chế độ hiện tại.
4. Giới hạn các thời gian cấu hình trong khoảng 1–60 giây.

## 2.2. Kiến trúc tổng thể

Phần mềm được tổ chức theo các lớp:

- **Phần cứng STM32/HAL:** GPIO cho đèn và nút; TIM2 tạo nhịp 10 ms; I2C1 điều khiển LCD.
- **Scheduler và software timer:** scheduler gọi một task ứng dụng chu kỳ 10 ms; software timer quản lý khoảng chờ của các pha.
- **Application/FSM:** `fsm.c` điều phối chuyển mode; các module `fsm_automatic.c`, `fsm_manual.c`, `fsm_tuning.c` cài đặt hành vi riêng.
- **Dữ liệu dùng chung:** `global.h/.c` định nghĩa mode hiện tại và thời gian đỏ, xanh, vàng.
- **Hiển thị:** LCD phản ánh mode, hướng dẫn thao tác và giá trị đang chỉnh.

Task ứng dụng được giữ cố định trong suốt quá trình chạy. Khi đổi mode, FSM xóa các software timer rồi khởi tạo trạng thái đầu của mode mới; cách này tránh sinh task mồ côi hoặc vượt giới hạn task của scheduler.

## 2.3. Thiết kế phần cứng và giao tiếp

Firmware hiện giả định tuyến 1 dùng D3/D4/D5 cho đỏ/vàng/xanh; tuyến 2 dùng D6/PC9/PA5 cho đỏ/vàng/xanh. LCD là loại 16x2 qua PCF8574, địa chỉ I2C 7-bit `0x27`. B1 chuyển mode; D7 đổi tuyến thủ công; D8 chọn trường thời gian; D9/D10 tăng/giảm thời gian.

Các chân và địa chỉ trên là giả định từ cấu hình phần cứng hiện có, không có sơ đồ đấu nối đi kèm dự án. Cần đối chiếu với mạch thực tế, đặc biệt điện áp và điện trở hạn dòng LED, trước khi nạp thử. Nếu module LCD dùng địa chỉ hoặc ánh xạ chân PCF8574 khác, cập nhật cấu hình driver.

## 3.4. Thiết kế máy trạng thái

### Máy trạng thái tổng thể

```mermaid
stateDiagram-v2
    [*] --> AUTO_CLEARANCE
    AUTO_CLEARANCE --> AUTOMATIC: hết T_red
    AUTOMATIC --> MANUAL_CLEARANCE: B1 / all red + reset timer
    MANUAL_CLEARANCE --> MANUAL: hết T_red
    MANUAL --> MANUAL_CLEARANCE: D7 / đổi tuyến, all red + reset timer
    MANUAL --> TUNING: B1 / all red + reset timer
    TUNING --> AUTO_CLEARANCE: B1 / all red + reset timer
    TUNING --> TUNING: D8 chọn thời gian; D9/D10 chỉnh giá trị
```

Mọi lần chuyển mode đều đưa đầu ra về tất cả đỏ và xóa timer cũ. Khi mode mới cần bật xanh, bộ định thời đỏ phải hết trước. Chế độ Tuning duy trì tất cả đỏ; khi thoát Tuning, Automatic bắt đầu lại từ đầu sau khoảng đỏ an toàn.

### FSM tự động

```mermaid
stateDiagram-v2
    [*] --> ALL_RED_TO_1
    ALL_RED_TO_1 --> R1_GREEN: hết T_red
    R1_GREEN --> R1_YELLOW: hết T_green
    R1_YELLOW --> ALL_RED_TO_2: hết T_yellow
    ALL_RED_TO_2 --> R2_GREEN: hết T_red
    R2_GREEN --> R2_YELLOW: hết T_green
    R2_YELLOW --> ALL_RED_TO_1: hết T_yellow
```

Trong pha xanh/vàng của một tuyến, tuyến còn lại giữ đỏ. Khoảng `T_red` là thời gian tất cả đỏ khi bàn giao quyền ưu tiên. Thời gian đỏ của một hướng trong chu kỳ thực tế còn bao gồm thời gian xanh/vàng của hướng đối diện.

### FSM bằng tay

FSM bắt đầu ở tất cả đỏ, sau `T_red` bật xanh tuyến 1. Mỗi lần nhấn D7, FSM tắt xanh hiện tại, bật hai đèn đỏ và chờ `T_red`; khi hết thời gian mới bật xanh tuyến được chọn. Nút nhấn trong lúc chờ sẽ cập nhật tuyến đích và khởi động lại thời gian an toàn.

### FSM chỉnh thời gian

FSM giữ hai tuyến đỏ. D8 chuyển vòng qua thời gian xanh, vàng, đỏ. D9 tăng và D10 giảm giá trị; giới hạn là 1–60 giây. LCD hiển thị tên tham số và giá trị mới sau mỗi thao tác.

## 3.5. Hiện thực FSM và bảo đảm an toàn

`FSM_Tick()` được gọi mỗi 10 ms trong task ứng dụng. Bộ điều phối `fsm.c` gọi module đang hoạt động và xóa toàn bộ timer trước khi khởi tạo mode mới. Các module dùng timer số 0 làm bộ định thời pha, nên một mode không thể thừa hưởng sự kiện timeout từ mode trước.

Tất cả lệnh xuất đèn đi qua `Traffic_SetSignals()`. Hàm này:

1. Chuyển yêu cầu đồng thời xanh hai tuyến thành tất cả đỏ.
2. Tắt cả hai đầu ra xanh và vàng trước.
3. Bật đỏ cho cả hai tuyến.
4. Chỉ sau đó mới bật vàng hoặc xanh được yêu cầu.

Do đó, ngay cả khi có lỗi gọi API với hai yêu cầu xanh, đầu ra vẫn về tất cả đỏ. Các bài kiểm thử host kiểm tra chuỗi trạng thái FSM, thời gian chuyển, đổi mode, chỉnh tham số và bất biến không có hai tuyến xanh cùng lúc. Kiểm thử host không thay thế kiểm thử tải và chạy liên tục trên bo mạch thực tế.

## Kiểm thử tích hợp cần thực hiện trên mạch

- Đối chiếu toàn bộ mapping LED, nút và LCD với sơ đồ đấu nối thật.
- Chạy tự động nhiều chu kỳ và quan sát chuyển đỏ-vàng-xanh, xác nhận không chồng lấn hai xanh.
- Chuyển mode ở từng pha, bao gồm lúc timer gần hết và khi đang chuyển all-red.
- Nhấn nút liên tục/giữ nút, thử giá trị thời gian biên 1 và 60 giây.
- Chạy liên tục ít nhất theo thời lượng kiểm thử của nhóm; theo dõi LCD, scheduler, task capacity và tình trạng treo/reset.
- Ghi lại kết quả thực tế; không ghi nhận các kiểm thử chưa chạy như đã đạt.
