//
// Created by xinitrix on 02.01.2027.
//

#ifndef THE_BOAT_CONTROL_H
#define THE_BOAT_CONTROL_H
#include <cstdint>
#include <functional>

enum class WndState {
    MAXIMIZE,
    MINIMIZE,
    HIDE,
    SHOW,
    ON_TOP,
    SET_ACTIVE,
};

struct WndProcParams {
    uint32_t msg;
    uintptr_t wp;
    uintptr_t lp;
};

class Control {
public:
    Control() = default;
    virtual ~Control() = default;

    Control(const Control&) = delete;
    Control& operator = (const Control&) = delete;

    void set_pos_size(int x, int y, int w, int h) const;
    void set_state(WndState state);
    void set_title(const char* title);
    void set_child(const Control* child) const;
    void set_font(void* font, bool redraw = true) const {
        wnd;
    }

    int get_width() const noexcept {
        return width;
    }
    int get_height() const noexcept {
        return height;
    }
    int get_posx() const noexcept {
        return posx;
    }
    int get_posy() const noexcept {
        return posy;
    }
    void* get_window_handle() const noexcept {
        return wnd;
    }
    void get_title(char** out) const {
    }
    bool isReady() const noexcept {
        return isReady_;
    }
    void invalidate(bool erase = false) const {}

    std::function<void(Control*)> onClose = nullptr;
    std::function<void(Control*)> onMinimize = nullptr;
    std::function<void(Control*)> onMaximize = nullptr;
    std::function<void(Control*, int, int)> onResize = nullptr;
    std::function<void(Control*, WndProcParams)> onProcess = nullptr;
    std::function<void(Control*)> onDestroy = nullptr;

protected:
    void* wnd;
    int posx, posy;
    int width, height;
    const char* title;
    struct Impl;
    bool isReady_ = false;


    // ProtectedOnClose выполняется до onClose.
    // onClose не вложена в ProtectdOnClose
    std::function<void(Control*)> ProtectedOnClose = nullptr;


    std::function<void(Control*)> ProtectedOnMinimize = nullptr;
    std::function<void(Control*)> ProtectedOnMaximize = nullptr;
    std::function<void(Control*, int, int)> ProtectedOnResize = nullptr;

    // если существует ProtectedOnProcess то onProcess выполняется внутри
    // ProtectedOnProcess, иначе onProcess выполняется самостоятельно.
    // onClose вложена в ProtectedOnClose при условии что ProtectedOnClose существует
    // причем вложенным onClose управляет сам наследник
    std::function<void(Control*, WndProcParams)> ProtectedOnProcess = nullptr;
    std::function<void(Control*)> ProtectedOnDestroy = nullptr;
};


#endif //THE_BOAT_CONTROL_H
