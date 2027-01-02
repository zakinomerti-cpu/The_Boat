//
// Created by xinitrix on 02.01.2027.
//

#include "control.h"
#include <cstdint>
#include <windows.h>


struct Control::Impl {
    static LRESULT CALLBACK GlobalWndProc
    (HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
    {
        Control* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = (CREATESTRUCT*)lp;
            self = (Control*)cs->lpCreateParams;
            self->wnd = hwnd;
            SetWindowLongPtrA(hwnd, GWLP_USERDATA,
                (LONG_PTR)self);
        }
        else
        {
            self = (Control*)
            GetWindowLongPtrA(hwnd, GWLP_USERDATA);
            if (self) {
                switch (msg) {
                    case WM_SIZE: {
                        RECT rect;
                        GetWindowRect(hwnd, &rect);
                        self->width = rect.right - rect.left;
                        self->height = rect.bottom - rect.top;
                        if (self->onResize) {
                            self->onResize(self, self->width, self->height);
                        }
                        if (self->ProtectedOnResize) {
                            self->ProtectedOnResize(self, self->width, self->height);
                        }
                        if (wp == SIZE_MINIMIZED) {
                            if (self->onMinimize) {
                                self->onMinimize(self);
                            }
                            if (self->ProtectedOnMinimize) {
                                self->ProtectedOnMinimize(self);
                            }
                        } else if (wp == SIZE_MAXIMIZED) {
                            if (self->onMaximize) {
                                self->onMaximize(self);
                            }
                            if (self->ProtectedOnMaximize) {
                                self->ProtectedOnMaximize(self);
                            }
                        }
                        return 0;
                    }
                    case WM_CLOSE: {
                        if (self->ProtectedOnClose) {
                            self->ProtectedOnClose(self);
                        }
                        if (self->onClose) {
                            self->onClose(self);
                            return 0;
                        }
                        break;
                    }
                    case WM_DESTROY: {
                        int result = 0;
                        if (self->ProtectedOnDestroy) {
                            self->ProtectedOnDestroy(self);
                        }
                        if (self->onDestroy) {
                            self->onDestroy(self);
                        }
                        self->wnd = nullptr;
                        SetWindowLongPtrA(hwnd, GWLP_USERDATA, 0);
                        return result;
                    }

                    default: {
                        WndProcParams params;
                        params.msg = msg;
                        params.wp = wp;
                        params.lp = lp;
                        if (self->ProtectedOnProcess) {
                            self->ProtectedOnProcess(self, params);
                        }
                        else if (self->onProcess) {
                            self->onProcess(self, params);
                        }
                    }
                }
            }
        }
        return DefWindowProcA(hwnd, msg, wp, lp);
    }
};

void Control::set_state(WndState state) {
    switch (state) {
        case WndState::SHOW:
            ShowWindow((HWND)wnd, SW_SHOW);
            return;
        case WndState::HIDE:
            ShowWindow((HWND)wnd, SW_HIDE);
            return;
        case WndState::MAXIMIZE:
            ShowWindow((HWND)wnd, SW_MAXIMIZE);
            return;
        case WndState::MINIMIZE:
            ShowWindow((HWND)wnd, SW_MINIMIZE);
            return;
        case WndState::ON_TOP:
            SetWindowPos(
                (HWND)wnd, nullptr, 0,0,0,0,
                SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE
            );
            return;
        case WndState::SET_ACTIVE:
            SetWindowPos(
                (HWND)wnd, nullptr, 0,0,0,0,
                SWP_NOMOVE|SWP_NOSIZE
            );
            return;
        default:
            MessageBoxA(nullptr, "unknown WndState", "", MB_OK);
            exit(-1);
    }
}

void Control::set_title(const char *title) {
    SetWindowTextA((HWND)wnd, title);
}

void Control::set_child(const Control* child) const {
    if (!child) {
        return;
    }
    auto ch = (HWND)child->wnd;
    LONG_PTR style = GetWindowLongPtrA(ch, GWL_STYLE);
    style |= WS_CHILD;
    SetWindowLongPtrA(ch, GWL_STYLE, style);
    SetParent(ch, (HWND)wnd);
    SetWindowPos(
        ch, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED
    );
}

void Control::set_pos_size(int x, int y, int w, int h) const {
    auto hwnd = (HWND)wnd;

    RECT rc{};
    GetWindowRect(hwnd, &rc);

    POINT pos{ rc.left, rc.top };
    ScreenToClient(GetParent(hwnd), &pos);

    int cur_w = rc.right - rc.left;
    int cur_h = rc.bottom - rc.top;

    UINT flags = SWP_NOZORDER | SWP_NOACTIVATE;
    if (x <= 0 && y <= 0) flags |= SWP_NOMOVE;
    if (w <= 0 && h <= 0) flags |= SWP_NOSIZE;

    SetWindowPos(
        hwnd, nullptr,
        x <= 0 ? pos.x : x,
        y <= 0 ? pos.y : y,
        w <= 0 ? cur_w : w,
        h <= 0 ? cur_h : h,
        flags
    );
}
