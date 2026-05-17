#include "JatekMester.hpp"
#include "MezoWidget.hpp"

using namespace genv;

JatekMester::JatekMester() : XX(800), YY(800) {
    gout.open(XX, YY);

    int mezo_meret = 80;
    int start_x = (XX - (8 * mezo_meret)) / 2;
    int start_y = (YY - (8 * mezo_meret)) / 2;

    for (int sor = 0; sor < 8 ; ++sor) {
        for (int oszlop = 0; oszlop < 8; ++oszlop) {

            MezoWidget * uj_mezo = new MezoWidget(start_x + oszlop * mezo_meret, start_y + sor *mezo_meret, mezo_meret, mezo_meret, sor, oszlop);

            uj_mezo->set_allapot(logika.get_mezo(sor, oszlop));

            widgets.push_back(uj_mezo);
        }
    }
}

void JatekMester::run() {
    event ev;
    while (gin >> ev && ev.keycode != key_escape) {
        if (ev.type == ev_mouse || ev.type == ev_key) {
            for (Widget * w : widgets) {
                w->handle(ev);
            }
        }
        gout << move_to(0, 0) << color(50, 50, 50) << box(XX, YY);

        for (Widget * w : widgets) {
            w->draw();
        }
        gout << refresh;
    }
}
