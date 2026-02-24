#### 🎯 MILESTONE 1: Cửa sổ sinh tử (The Window)

* **Mục tiêu:** Chạy code, bật lên được cái cửa sổ Windows đen ngòm (đặt tên là "UET K70"), và khi bấm dấu X đỏ ở góc, cửa sổ phải đóng lại đàng hoàng, chương trình kết thúc không bị treo.
* **Nơi cần sửa:** Hàm `init()` và hàm `handleEvents()`.
* **Từ khóa bắt buộc cậu phải Google:** `SDL_Init`, `SDL_CreateWindow`, `SDL_CreateRenderer`, `SDL_QUIT`.
DONE

#### 🎯 MILESTONE 2: Ánh sáng đầu tiên (Render Clear)

* **Mục tiêu:** Màn hình đen chán quá. Hãy đổi màu nền cửa sổ thành màu Xanh dương hoặc Đỏ rực.
* **Nơi cần sửa:** Hàm `render()`.
* **Từ khóa bắt buộc phải Google:** `SDL_SetRenderDrawColor`, `SDL_RenderClear`, `SDL_RenderPresent`.
* *(Tư duy: Set màu cọ vẽ -> Lấy cọ quẹt tẩy sạch màn hình -> Đẩy hình ảnh ra cho người dùng xem).*
DONE

#### 🎯 MILESTONE 3: Thực thể xuất hiện (The Player)

* **Mục tiêu:** Chưa cần file ảnh `.png` vội. Vẽ một cái Hình vuông màu Trắng kích thước 50x50 nằm giữa màn hình. Đó chính là nhân vật của cậu.
* **Nơi cần sửa:** Vẫn là hàm `render()`.
* **Từ khóa bắt buộc phải Google:** `SDL_Rect`, `SDL_RenderFillRect`.
* **NOTE:** Để biến global -> khai báo character lên private làm class variable; private trong class chỉ là bản vẽ (khai báo biến chứ không được gán logic, chạy function lung tung trong này)
DONE

#### 🎯 MILESTONE 4: Thổi hồn (Movement)

* **Mục tiêu:** Bấm phím mũi tên phải  hình vuông nhích sang phải. Bấm trái  nhích sang trái.
* **Nơi cần sửa:** Hàm `handleEvents()` (để bắt sự kiện phím) và cập nhật tọa độ hình vuông ở hàm `render()`.
* **Từ khóa bắt buộc phải Google:** `SDL_KEYDOWN`, `SDLK_RIGHT`, `SDLK_LEFT`.
* **NOTE:** KEYDOWN là tín hiệu thể hiện user vừa nhấn xuống 1 phím trên keyboard!!! | Bản chất việc thu tín hiệu và cụ thể hóa nó ra thành 1 ký tự nhận biết chỉ là struct lồng struct (BB Nga): Struct == Thùng cát tông: SDL_Event là cái thùng to, chứa tất cả thông tin về tín hiệu input của user -> Khi nhấn 1 phím (Tín hiệu SDL_KEYDOWN) thì ta cần lục tiếp trong thùng Event, tìm thấy thằng key (thùng chứa tất cả tín hiệu của struct KEYDOWN) -> Mở tiếp thùng key tìm thùng chứa ký tự cụ thể hóa là keysym (key symbol là 1 cái struct con chứa quy ước từ tín hiệu ra ký tự cụ thể) -> Bới nốt trong keysym tìm được cái tờ giấy ghi kí tự cần tìm gọi là sym (sym = một ký tự nào đó thể hiện 1 quy ước để máy tính hiểu bạn đang bấm vào nút gì trên bàn phím)
DONE

#### Nhận xét: Có 2 bug: BUG OS KEY REPEATE DELAY (Khi đè 1 phím di chuyển, nhân vật bị khựng lại 1 nhịp rồi mới chạy liên tục) và BUG SCREEN TEARING (Khi chạy liên tục, màn hình quét frames từ trên xuống -> Di chuyển nhanh quá lỗi hiển thị frame nên nhân vật bị rách đôi 1 nhịp rồi phục hồi)
* -> FIX: 
* **BUG TEARING:**: Sửa flags của SDL_CreateRenderer trong init() -> Dùng ACCELERATED để ép máy tính dùng GPU vẽ cho mượt, không dùng CPU | Dùng PRESENTVSYNC để ép vòng lặp while chờ vẽ hết 1 frames mới hiển thị -> Khóa cứng 60 FPS
* **BUG DELAY**: Phá bỏ giới hạn bàn phím, thay cộng trừ trực tiếp thành tín hiệu và if-else

#### Nhận xét: Sau khi fix 2 bug trên đã rất clean, mà lại xuất hiện bug: Có quá nhiều tín hiệu đầu vào (chuột di chuyển) khiến hàm event bị quá tải mà 60 FPS -> Đợi mấy trăm giây để đến được tín hiệu di chuyển

#### 🎯 MILESTONE 5: Smooth Movement, VSYNC & Clean Game Loop
* **FIX BUG:** Ép vòng while vào thằng truyền tín hiệu SDL_PollEvent(&event)
