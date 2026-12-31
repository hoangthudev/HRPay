#include "ui/ConsoleMenu.h"
#include "ui/Tui.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace hr::tui {
namespace {

// Dùng bộ đệm riêng để giữ nguyên màn hình PowerShell và chế độ nhập khi thoát.
struct Terminal {
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE original = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE output = INVALID_HANDLE_VALUE;
    DWORD mode = 0;

    bool start() {
        DWORD outMode;
        if (!GetConsoleMode(input,&mode) || !GetConsoleMode(original,&outMode)) return false;
        output = CreateConsoleScreenBuffer(GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,
                                           nullptr,CONSOLE_TEXTMODE_BUFFER,nullptr);
        if (output == INVALID_HANDLE_VALUE) return false;
        const DWORD flags = (mode | ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT)
            & ~(ENABLE_QUICK_EDIT_MODE | ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT |
                ENABLE_PROCESSED_INPUT | ENABLE_VIRTUAL_TERMINAL_INPUT);
        CONSOLE_CURSOR_INFO cursor{20,FALSE};
        SetConsoleCursorInfo(output,&cursor);
        return SetConsoleMode(input,flags) && SetConsoleActiveScreenBuffer(output);
    }

    ~Terminal() {
        if (output != INVALID_HANDLE_VALUE) {
            SetConsoleActiveScreenBuffer(original);
            SetConsoleMode(input,mode);
            CloseHandle(output);
        }
    }

    bool render(Screen& screen,SMALL_RECT& window) {
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(output,&info)) return false;
        window = info.srWindow;
        const COORD size{short(window.Right-window.Left+1),short(window.Bottom-window.Top+1)};
        const auto frame = screen.draw(size.X,size.Y);
        constexpr WORD palette[]{0x0f,0x17,0x08,0x0b,0xb0,0x70,0x1f,0x0a,0x0e,0x0c,0x30};
        std::vector<CHAR_INFO> buffer(frame.cells.size());
        for (size_t i=0;i<buffer.size();++i) {
            buffer[i].Char.UnicodeChar = frame.cells[i].ch;
            buffer[i].Attributes = palette[int(frame.cells[i].color)];
        }
        return WriteConsoleOutputW(output,buffer.data(),size,{0,0},&window);
    }
};

Event translate(const KEY_EVENT_RECORD& key) {
    switch (key.wVirtualKeyCode) {
    case VK_UP: return {Key::Up};
    case VK_DOWN: return {Key::Down};
    case VK_LEFT: return {Key::Left};
    case VK_RIGHT: return {Key::Right};
    case VK_HOME: return {Key::Home};
    case VK_END: return {Key::End};
    case VK_PRIOR: return {Key::PageUp};
    case VK_NEXT: return {Key::PageDown};
    case VK_TAB: return {key.dwControlKeyState & SHIFT_PRESSED ? Key::BackTab : Key::Tab};
    case VK_RETURN: return {Key::Enter};
    case VK_ESCAPE: return {Key::Escape};
    case VK_BACK: return {Key::Backspace};
    case VK_DELETE: return {Key::Delete};
    case VK_F2: return {Key::Add};
    case VK_F3: return {Key::Find};
    case VK_F4: return {Key::Edit};
    case VK_F5: return {Key::Period};
    case VK_F6: return {Key::One};
    case VK_F7: return {Key::Month};
    case VK_F8: return {Key::Export};
    case VK_F9: return {Key::Reload};
    }
    if (key.uChar.UnicodeChar==21) return {Key::Clear};
    if (key.uChar.UnicodeChar==3) return {Key::Quit};
    return {Key::Character,key.uChar.UnicodeChar};
}

bool runTerminal(HRPaySystem& app) {
    Terminal terminal;
    if (!terminal.start()) return false;
    Screen screen(app);
    SMALL_RECT window{};
    bool repaint = true;
    while (!screen.finished()) {
        if (repaint && !terminal.render(screen,window)) return false;
        repaint = false;
        INPUT_RECORD record{};
        DWORD count;
        if (!ReadConsoleInputW(terminal.input,&record,1,&count)) return false;
        if (record.EventType == WINDOW_BUFFER_SIZE_EVENT) repaint = true;
        if (record.EventType == KEY_EVENT && record.Event.KeyEvent.bKeyDown) {
            const auto& key = record.Event.KeyEvent;
            const auto event = translate(key);
            if (event.key==Key::Character && event.character<32) continue;
            const int times = event.key==Key::Enter || event.key==Key::Escape ? 1 : key.wRepeatCount;
            for (int i=0;i<times && !screen.finished();++i) screen.handle(event);
            repaint = true;
        }
        if (record.EventType == MOUSE_EVENT) {
            const auto& mouse = record.Event.MouseEvent;
            if (!mouse.dwEventFlags && (mouse.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED)) {
                screen.handle({Key::Click,0,mouse.dwMousePosition.X-window.Left,mouse.dwMousePosition.Y-window.Top});
                repaint = true;
            } else if (mouse.dwEventFlags == MOUSE_WHEELED) {
                screen.handle({short(HIWORD(mouse.dwButtonState))>0 ? Key::Up : Key::Down});
                repaint = true;
            }
        }
    }
    return true;
}
} // namespace
} // namespace hr::tui
#endif

void hr::ConsoleMenu::runInteractive() {
#ifdef _WIN32
    if (tui::runTerminal(app)) return;
#endif
    run();
}
