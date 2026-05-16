#include "JatekMester.hpp"

using namespace genv;

JatekMester::JatekMester() : XX(800), YY(800) {
    gout.open(XX, YY);
}

void JatekMester::run() {
    event ev;

    while (gin >>  ev && ev.keycode != key_escape) {
        if (ev.type == ev_mouse || ev.type == ev_key) {
            for (Widget * w : widgets) {
                w->handle(ev);
            }
        }

        gout << move_to(0,0 ) << color(0,0,0 ) << box(XX, YY);
        for (Widget * w : widgets) {
            w->draw();
        }
        gout << refresh;
    }
}