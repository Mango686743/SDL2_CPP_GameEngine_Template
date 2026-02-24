#include <SDL2/SDL.h>
#include <iostream>

class Game
{
private: // Private là nơi bản vẽ (Tức là chỉ khai báo biến, không được gán phép toán logic hay thực hiện function nào ở đây)
    bool isRunning, goUp, goDown, goRight, goLeft;
    SDL_Window *window;     // Con trỏ quản lý cái cửa sổ Windows (Kiểu dữ liệu SDL_Window như 1 tòa nhà, kích thước lớn nên trỏ pointer)
    SDL_Renderer *renderer; // Con trỏ quản lý cây cọ vẽ màn hình (Tương tự window)
    // Khai báo character
    SDL_Rect character; // SDL_Rect là 1 struct, chứa 4 thông tin x,y,w,h để build 1 hình chữ nhật (rectangle)

public:
    // 1. Constructor: Cài đặt giá trị ban đầu (Encapsulation)
    Game()
    {
        isRunning = false; // Công tắc bật, tắt game
        goUp = false;
        goDown = false;
        goRight = false;
        goLeft = false;
        window = nullptr; // LUÔN LUÔN khởi tạo con trỏ bằng nullptr. Nhớ bài cũ không?
        renderer = nullptr;
    }

    // 2. Khởi tạo SDL, Cửa sổ, và Cọ vẽ
    void init(const char *title, int width, int height)
    {
        // GỢI Ý: Cậu phải gọi SDL_Init() ở đây.
        // Sau đó dùng SDL_CreateWindow() gán vào biến window.
        // Nếu thất bại, phải in ra lỗi SDL_GetError().
        SDL_Init(SDL_INIT_EVERYTHING);                                                                      // Gọi giám đốc điều hành SDL mở hết mọi tính năng
        window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0); // SDL_Window * SDL_CreateWindow(const char *title, int x, int y, int w, int h, Uint32 flags);
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);    // SDL_Renderer * SDL_CreateRenderer(SDL_Window * window, int index, Uint32 flags);
        character.x = 400, character.y = 300, character.w = 50, character.h = 50;                           // Mặc định gốc tọa độ O(0,0) nằm upper left -> x tăng di chuyển sang phải, y tăng di chuyển sang trái
        isRunning = true;                                                                                   // Mở khóa vòng lặp chạy game
    }

    // 3. Bắt phím bấm, chuột (Nơi nhận mọi dữ liệu về hành động(input) của user)
    void handleEvents()
    {
        SDL_Event event;              // SDL_Event là 1 kiểu dữ liệu (Một cái struct kích thước 56 bytes - như hộp bìa cát tông nên không cần pointer như window, renderer)
        while (SDL_PollEvent(&event)) // SDL_PollEvent là hàm nhận dữ liệu về hành động người dùng, khi bấm X thì truyền về số 256 -> Ném vào địa chỉ event
        {
            switch (event.type) // event.type == 256 (type nó trả về giá trị của 1 biến trong struct event thôi)
            {
            case SDL_QUIT: // SDL quy ước SDL_QUIT == 256 (Tín hiệu khi user tắt chương trình bằng dấu X)
                isRunning = false;
                break;
            case SDL_KEYDOWN:                 // Event KEYDOWN tức là tín hiệu khi 1 phím nào đó được ấn xuống (Ngược lại KEYUP là khi user nhả phím, không ấn nữa)
                switch (event.key.keysym.sym) // Struct lồng Struct -> Tìm ký tự tận cùng
                {
                case SDLK_RIGHT: // Cứ liên quan tới phím (keyboard) -> Trong SDLK có chữ K là Key
                case SDLK_d:     // Nếu ấn mũi tên phải/ chữ D -> di chuyển phải
                    goRight = true;
                    break; // NHỚ LÀ SWITCH PHẢI CÓ BREAK ĐỂ TRÁNH BỊ FALL-THROUGH
                case SDLK_LEFT:
                case SDLK_a: // Tương tự di chuyển trái
                    goLeft = true;
                    break;
                case SDLK_UP:
                case SDLK_w:
                    goUp = true;
                    break;
                case SDLK_DOWN:
                case SDLK_s:
                    goDown = true;
                    break;
                }
                break;      // Nhớ break cả ở đây nữa
            case SDL_KEYUP: // Event KEYUP tức là tín hiệu khi 1 phím nào đó được thả ra (Fix bug ấn 1 phát tín hiệu true -> di chuyển không dừng của case KEYDOWN)
                switch (event.key.keysym.sym)
                {
                case SDLK_RIGHT:
                case SDLK_d:
                    goRight = false;
                    break;
                case SDLK_LEFT:
                case SDLK_a:
                    goLeft = false;
                    break;
                case SDLK_UP:
                case SDLK_w:
                    goUp = false;
                    break;
                case SDLK_DOWN:
                case SDLK_s:
                    goDown = false;
                    break;
                }
                break;
            }
        }
    }

    void update() // Thay đổi nhân vật qua tín hiệu của HandleEvent
    {
        // FIX BUG DELAY: chia nhỏ HandleEvent thành 2 hàm xử lý 2 công việc (Dùng 4 lệnh if tránh lỗi không di chuyển được chéo vì else if bị bỏ qua)
        if (goRight)
        {
            character.x += 5;
        }
        if (goLeft)
        {
            character.x -= 5;
        }
        if (goUp)
        {
            character.y -= 5;
        }
        if (goDown)
        {
            character.y += 5;
        }
    }
    // 4. Vẽ mọi thứ lên màn hình
    void render()
    {
        // GỢI Ý:
        // 1. Xóa màn hình cũ (SDL_RenderClear)
        // 2. Vẽ cái mới
        // 3. Cập nhật lên màn hình (SDL_RenderPresent)

        SDL_SetRenderDrawColor(renderer, 255, 0, 255, SDL_ALPHA_OPAQUE); // Đổi cọ màu mới: RGB(255,0,255) -> Màu hồng cánh sen
        SDL_RenderClear(renderer);                                       // Lấy cọ vẽ lên bảng

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE); // Set lại màu vẽ character
        SDL_RenderFillRect(renderer, &character);                    // Tô màu cho cái cục rectangle đó (Giống cái event bên trên, khởi tạo character -> &character)

        SDL_RenderPresent(renderer); // Vứt bức tranh cũ, show bức tranh mới thằng renderclear mới vẽ (Thằng này luôn nằm cuối hàm để lưu lại mọi thay đổi)
    }

    // 5. Destructor: Bài học dọn rác cực kỳ nghiêm trọng
    ~Game()
    {
        // MẢNG thì dùng delete[]. Còn SDL thì có hàm dọn riêng.
        // Cậu phải tra cứu cách hủy window, hủy renderer và SDL_Quit() ở đây.
        SDL_DestroyRenderer(renderer); // Bẻ gãy cọ vẽ
        SDL_DestroyWindow(window);     // Đập vỡ bảng vẽ window
        SDL_Quit();                    // Rút phích cắm toàn bộ hệ thống SDL
        std::cout << "Da don dep RAM sach se, khong lo tran bo nho!" << std::endl;
    }

    bool running() { return isRunning; }
};

int main()
{
    Game *myGame = new Game(); // Cấp phát động
    myGame->init("UET K70 - Game Dau Tay", 800, 600);

    // ĐÂY LÀ TRÁI TIM CỦA GAME (Game Loop)
    while (myGame->running())
    {
        myGame->handleEvents(); // Thu và truyền tín hiệu
        myGame->update();       // Tiếp nhận tín hiệu của thằng trên và xử lý
        myGame->render();       // Vẽ để cập nhật frames mới
    }

    delete myGame; // Gọi Destructor dọn dẹp
    return 0;
}