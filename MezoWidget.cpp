#include "MezoWidget.hpp"

using namespace genv;

MezoWidget::MezoWidget(int x, int y, int sx, int sy, int sor, int oszlop)
    : Widget(x, y, sx, sy), _sor(sor), _oszlop(oszlop), _allapot(0), _szabalyos_lepes(false) {
}
void MezoWidget::set_szabalyos_lepes(bool sz) {
    _szabalyos_lepes = sz;
}
void MezoWidget::draw() const {
    gout << move_to(_x, _y) << color(0, 0, 0) << box(_size_x, _size_y);
    gout << move_to(_x + 1, _y + 1) << color(0, 150, 0) << box(_size_x - 2, _size_y - 2);

    if (_allapot == 0 && _szabalyos_lepes) {
        gout << move_to(_x + _size_x / 2 - 5, _y + _size_y / 2 - 5)
             << color(0, 200, 0) << box(10, 10);
    }
    if (_allapot == 1) {
        gout << move_to(_x + 10, _y + 10) << color(0, 0, 0) << box(_size_x - 20, _size_y - 20);
    }
    else if (_allapot == 2) {
        gout << move_to(_x + 10, _y + 10) << color(255, 255, 255) << box(_size_x - 20, _size_y - 20);
    }
}

void MezoWidget::handle(event ev) {}
void MezoWidget::set_allapot(int a) { _allapot = a; }
int MezoWidget::get_allapot() const { return _allapot; }