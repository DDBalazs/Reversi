#ifndef WIDGET_HPP
#define WIDGET_HPP

#include "graphics.hpp"

class Widget {
protected:
    int _x, _y, _size_x, _size_y;
    bool _is_focused;

public:
    Widget(int x, int y, int sx, int sy);
    virtual ~Widget() = default;

    virtual void draw() const = 0;
    virtual void handle(genv::event ev) = 0;

    virtual bool is_selected(int mouse_x, int mouse_y) const;

    virtual void set_focus(bool f) { _is_focused = f; }
};

#endif