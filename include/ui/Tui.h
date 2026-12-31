#ifndef HRPAY_UI_TUI_H
#define HRPAY_UI_TUI_H

#include "HRPaySystem.h"

namespace hr::tui {

enum class Key {
    Character, Up, Down, Left, Right, Home, End, PageUp, PageDown, Tab, BackTab,
    Enter, Escape, Backspace, Delete, Add, Find, Edit, Period, One, Month, Export,
    Reload, Clear, Click, Quit
};

struct Event {
    Key key;
    wchar_t character = 0;
    int x = 0, y = 0;
};

enum class Color { Base, Rail, Dim, Accent, Selected, Header, Button, Good, Alert, Error, Input };
struct Cell {
    wchar_t ch = L' ';
    Color color = Color::Base;
};

struct Frame {
    int width, height;
    std::vector<Cell> cells;
    Frame(int w, int h);
    void put(int x, int y, const Text& value, Color color, int width = -1);
    void fill(int x, int y, int width, Color color);
};

std::wstring wide(const Text& value);
Text utf8(const std::wstring& value);
Text configText(const Employee& e);

class Screen {
public:
    explicit Screen(HRPaySystem& system);
    Frame draw(int width, int height);
    void handle(Event event);
    bool finished() const { return done; }

private:
    enum class Page { Home, People, Work, Pay, Reports };
    enum class Dialog { None, Add, Edit, Search, Period, Log, Revise, Remove, Erase,
                        One, Month, Export, Detail, Reload, Exit };
    struct Field {
        Text code, label;
        std::wstring value;
        Ids options;
        Field(Text key, Text title, Text initial = {}, Ids choices = {});
    };
    struct Hit {
        int x, y, width;
        enum Kind { Nav, Row, Action, Input, Accept, Cancel } kind;
        int index;
    };
    HRPaySystem& app;
    PayPeriod period;
    Page page = Page::Home;
    Dialog dialog = Dialog::None;
    bool done = false, nav = true, failed = false, compact = false;
    int selected = 0, pageSize = 1, focus = 0, cursor = 0;
    Text query, employee, message, title, prompt, accept;
    Ids ids;
    Logs logs;
    std::vector<Field> fields;
    std::vector<Hit> hits;

    void refresh();
    void navigate(Page target);
    void open(Dialog type, Text heading, Text hint, Text button);
    void close(Text notice = {});
    void selectField(int index);
    void salaryFields(const SalaryUpdateInput* cfg = nullptr);
    void employeeForm(bool edit);
    void payrollForm(bool one);
    void submit();
    void action(Key key);
    void input(Event event);
    void click(int x, int y);
    void drawDialog(Frame& frame);
    void drawContent(Frame& frame);
    void button(Frame& frame, int& x, int y, Text label, Key key);
    Text value(const Text& code) const;
    Text current() const;
    bool hasSheet() const;
};

} // namespace hr::tui
#endif
