#include "JatekMester.hpp"
#include "MezoWidget.hpp"
#include <iostream>
#include <string>

using namespace genv;
using namespace std;

JatekMester::JatekMester() : XX(800), YY(800) {
    gout.open(XX, YY);
    gout << font("LiberationSans-Regular.ttf", 24);

    int mezo_meret = 80;
    int start_x = (XX - (8 * mezo_meret)) / 2;
    int start_y = (YY - (8 * mezo_meret)) / 2;

    for (int sor = 0; sor < 8; ++sor) {
        for (int oszlop = 0; oszlop < 8; ++oszlop) {
            MezoWidget* uj_mezo = new MezoWidget(
                start_x + oszlop * mezo_meret,
                start_y + sor * mezo_meret,
                mezo_meret, mezo_meret,
                sor, oszlop
            );
            widgets.push_back(uj_mezo);
        }
    }

    ref_grafika();
    logika.console_draw();
}

JatekMester::~JatekMester() {
    for (Widget* w : widgets) {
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
        if (ev.type == ev_mouse && ev.button == btn_left && !logika.jatek_vege) {
            for (Widget * w : widgets) {
                if (w->is_selected(ev.pos_x, ev.pos_y)) {
                    MezoWidget* mw = dynamic_cast<MezoWidget*>(w);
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

        if (!logika.jatek_vege) {
            std::string szoveg = (logika.get_jelenlegi_jatekos() == 1) ? "Soron levo jatekos: FEKETE" : "Soron levo jatekos: FEHER";
            
            int szoveg_x = (XX - gout.twidth(szoveg)) / 2;

            if (logika.get_jelenlegi_jatekos() == 1) {
                gout << move_to(szoveg_x, 45) << color(0, 0, 0) << text(szoveg);
            } else {
                gout << move_to(szoveg_x, 45) << color(255, 255, 255) << text(szoveg);
            }
        } else {
            int f_pont = logika.get_fekete_pont();
            int v_pont = logika.get_feher_pont();
            std::string szoveg;

            if (f_pont > v_pont) {
                szoveg = "JATEK VEGE! A FEKETE JATEKOS NYERT!";
            } else if (v_pont > f_pont) {
                szoveg = "JATEK VEGE! A FEHER JATEKOS NYERT!";
            } else {
                szoveg = "JATEK VEGE! DONTETLEN ENYVES MERKOZES!";
            }
            int szoveg_x = (XX - gout.twidth(szoveg)) / 2;
            gout << move_to(szoveg_x, 45) << color(255, 50, 50) << text(szoveg);
        }
        string stat_szoveg = "Allas -> Fekete: " + to_string(logika.get_fekete_pont()) +
                                  " pont  |  Feher: " + to_string(logika.get_feher_pont()) + " pont";
        int stat_x = (XX - gout.twidth(stat_szoveg)) / 2;

        gout << move_to(stat_x, 760) << color(230, 230, 150) << text(stat_szoveg);

        gout << refresh;
    }
}