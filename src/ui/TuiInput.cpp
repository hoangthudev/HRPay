#include "ui/Tui.h"

#include <algorithm>
#include <limits>

namespace hr::tui {

void Screen::input(Event event) {
    const Key k = event.key;
    const int count = int(fields.size());
    if (k == Key::Escape) return close();
    if (k == Key::Tab || k == Key::Down) return selectField(focus+1);
    if (k == Key::BackTab || k == Key::Up) return selectField(focus-1);
    if (k == Key::Enter) {
        if (focus < count) return selectField(focus+1);
        if (focus == count) return submit();
        return close();
    }
    if (focus >= count) {
        if (k == Key::Left || k == Key::Right) selectField(focus == count ? count+1 : count);
        return;
    }
    auto& field = fields[focus];
    if (!field.options.empty()) {
        if (k != Key::Left && k != Key::Right) return;
        const auto& options = field.options;
        const auto pos = std::find(options.begin(),options.end(),utf8(field.value)) - options.begin();
        field.value = wide(options[(pos + options.size() + (k == Key::Left ? -1 : 1)) % options.size()]);
        fields.erase(std::find_if(fields.begin(), fields.end(), [](const Field& f) {
            return f.code == "LC" || f.code == "DG";
        }), fields.end());
        salaryFields();
        return;
    }
    auto& text = field.value;
    switch (k) {
    case Key::Home: cursor = 0; break;
    case Key::End: cursor = int(text.size()); break;
    case Key::Left: cursor = std::max(0,cursor-1); break;
    case Key::Right: cursor = std::min(int(text.size()),cursor+1); break;
    case Key::Backspace: if (cursor) text.erase(--cursor,1); break;
    case Key::Delete: text.erase(cursor,1); break;
    case Key::Clear: text.clear(); cursor = 0; break;
    case Key::Character:
        if (event.character >= 32 && !(event.character >= 0xd800 && event.character <= 0xdfff)) {
            text.insert(text.begin()+cursor,event.character);
            ++cursor;
        }
        break;
    default: break;
    }
}

void Screen::click(int x, int y) {
    for (auto hit : hits) {
        if (hit.y != y || x < hit.x || x >= hit.x+hit.width) continue;
        switch (hit.kind) {
        case Hit::Nav: navigate(Page(hit.index)); break;
        case Hit::Row: selected = hit.index; nav = false; break;
        case Hit::Action:
            nav = false;
            if (Key(hit.index) == Key::Escape) handle({Key::Escape});
            else action(Key(hit.index));
            break;
        case Hit::Input:
            selectField(hit.index);
            if (!fields[focus].options.empty()) input({x < hit.x + hit.width/2 ? Key::Left : Key::Right});
            else cursor = std::clamp(x-hit.x + std::max(0,cursor-hit.width+1),0,cursor);
            break;
        case Hit::Accept: submit(); break;
        case Hit::Cancel: close(); break;
        }
        return;
    }
}

void Screen::handle(Event event) {
    const auto k = event.key;
    if (compact && k != Key::Escape && k != Key::Quit) return;
    message.clear();
    failed = false;
    try {
        if (compact) { done = true; return; }
        if (k == Key::Click) return click(event.x,event.y);
        if (dialog != Dialog::None) return input(event);
        if (k == Key::Character && event.character >= L'0' && event.character <= L'4')
            return navigate(Page(event.character-L'0'));
        if (k == Key::Escape || k == Key::Left) {
            if (!employee.empty()) {
                const Text id = employee;
                employee.clear();
                selected = int(std::find(ids.begin(),ids.end(),id)-ids.begin());
                refresh();
            } else if (!query.empty()) {
                query.clear();
                selected = 0;
                refresh();
            } else if (!nav) nav = true;
            else if (k == Key::Escape) action(Key::Quit);
            return;
        }
        if (k == Key::Tab || k == Key::BackTab) { nav = !nav; return; }
        if (nav && (k == Key::Up || k == Key::Down)) {
            navigate(Page((int(page)+(k == Key::Up ? 4 : 1))%5));
            nav = true;
            return;
        }
        if (nav && (k == Key::Enter || k == Key::Right)) { nav = false; return; }
        if (k == Key::Up || k == Key::Down || k == Key::PageUp || k == Key::PageDown ||
            k == Key::Home || k == Key::End) {
            if (k == Key::Home) selected = 0;
            else if (k == Key::End) selected = std::numeric_limits<int>::max();
            else selected += k == Key::Up ? -1 : k == Key::Down ? 1 : k == Key::PageUp ? -pageSize : pageSize;
            refresh();
            return;
        }
        action(k);
    } catch (const ValidationException& e) {
        failed = true;
        const Text code = e.getErrorCode();
        message = "[" + code + "] " + e.what();
        for (int i = 0; i < int(fields.size()); ++i) {
            if (fields[i].code == code.substr(0,2) || (fields[i].code=="TH" && code.substr(0,2)=="NM")) {
                selectField(i);
                break;
            }
        }
    } catch (const std::exception& e) {
        failed = true;
        message = Text("Không hoàn tất thao tác. ") + e.what();
    }
}

} // namespace hr::tui
