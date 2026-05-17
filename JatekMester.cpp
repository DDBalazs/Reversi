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
    ref_grafika();
    logika.console_draw();
}

JatekMester::~JatekMester() {
    for (Widget * w : widgets) {
        delete w;
    }
}

void JatekMester::ref_grafika() {
    int akt_jatekos = logika.get_jelenlegi_jatekos();

    for (Widget* w : widgets) {
        MezoWidget* mw = dynamic_cast<MezoWidget*>(w);
        if (mw) {
            int s = mw->get_sor();
            int o = mw->get_oszlop();

            mw->set_allapot(logika.get_mezo(s, o));

            if (!logika.jatek_vege && logika.szabalyos_lepes_e(s, o, akt_jatekos)) {
                mw->set_szabalyos_lepes(true);
            } else {
                mw->set_szabalyos_lepes(false);
            }
        }
    }
}


void JatekMester::run() {
    event ev;
    while (gin >> ev && ev.keycode != key_escape) {

        if (ev.type == ev_mouse && ev.button == btn_left) {
            for (Widget * w : widgets) {
                if (w->is_selected(ev.pos_x, ev.pos_y)) {
                    MezoWidget * mw = dynamic_cast<MezoWidget *>(w);
                    if (mw) {
                        bool sikeres = logika.lepes(mw->get_sor(), mw->get_oszlop());

                        if (sikeres) {
                            ref_grafika();
                            logika.console_draw();
                        }
                    }
                }
            }
        }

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