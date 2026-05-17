#include "ReversiLogika.hpp"
#include <iostream>

using namespace std;

ReversiLogika::ReversiLogika() {
    palya = vector<vector<int>>(8 , vector<int>(8 , 0 ));

    palya[3][3] = 2;
    palya[4][4] = 2;
    palya[3][4] = 1;
    palya[4][3] = 1;
    jakos = 1;
    jatek_vege = false;
}

int ReversiLogika::get_mezo(int sor, int oszlop) const {
    if (sor >= 0 && sor < 8 && oszlop >= 0 && oszlop < 8) {
        return palya[sor][oszlop];
    }
    return 0;
}

void ReversiLogika::console_draw() const {
    cout << "\n  0 1 2 3 4 5 6 7\n";
    for (int sor = 0; sor < 8; ++sor) {
        cout << sor << " ";

        for (int oszlop = 0; oszlop < 8; ++oszlop) {
            if (palya[sor][oszlop] == 0) {
                cout << ". ";
            }
            else if (palya[sor][oszlop] == 1) {
                cout << "F ";
            }
            else if (palya[sor][oszlop] == 2) {
                cout << "V ";
            }
        }
        cout << "\n";
    }
    cout << "Jelenleg a(z) " << jakos << ". jatekos lep.\n";

    if (jatek_vege) {
        cout << "\n*** JATEK VEGE ***\n";
        cout << "Fekete (1): " << get_fekete_pont() << " pont\n";
        cout << "Feher (2): " << get_feher_pont() << " pont\n";
    }
}

bool ReversiLogika::lepes(int sor, int oszlop) {
    if (sor < 0 || sor >= 8 || oszlop < 0 || oszlop >= 8 || palya[sor][oszlop] != 0) {
        return false;
    }
    bool szabaly_step = false;
    int ellenfel = (jakos == 1) ? 2 : 1;

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int r = sor + dr;
            int c = oszlop + dc;
            bool talalt_ellenfel = false;

            while (r >= 0 && r < 8 && c >= 0 && c < 8 && palya[r][c] == ellenfel) {
                talalt_ellenfel = true;
                r += dr;
                c += dc;
            }

            if (talalt_ellenfel && r >= 0 && r < 8 && c >= 0 && c < 8 && palya[r][c] == jakos) {
                szabaly_step = true;

                int forgat_r = sor + dr;
                int forgat_c = oszlop + dc;

                while (forgat_r != r || forgat_c != c) {
                    palya[forgat_r][forgat_c] = jakos;
                    forgat_r += dr;
                    forgat_c += dc;
                }
            }
        }
    }

    if (szabaly_step) {
        palya[sor][oszlop] = jakos;
        jakos = ellenfel;

        if (!tud_e_lepni(jakos)) {
            jakos = (jakos == 1) ? 2 : 1;
            if (!tud_e_lepni((jakos))) {
                jatek_vege = true;
            }
        }
        return true;
    }
    return false;
}

bool ReversiLogika::tud_e_lepni(int p_player) const {
    int ellenfel = (p_player == 1) ? 2 : 1;

    for (int sor = 0; sor < 8; ++sor) {
        for (int oszlop = 0; oszlop < 8; ++oszlop) {

            if (palya[sor][oszlop] != 0) continue;

            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) continue;

                    int r = sor + dr;
                    int c = oszlop + dc;
                    bool talalt_ellenfel = false;

                    while (r >= 0 && r<8 && c>=0 && c<8 && palya[r][c] == ellenfel) {
                        talalt_ellenfel = true;
                        r += dr;
                        c += dc;
                    }

                    if (talalt_ellenfel && r>=0 && r<8 && c>=0 && c<8 && palya[r][c] == p_player) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

int ReversiLogika::get_fekete_pont() const {
    int pont = 0;
    for (int s = 0; s < 8; ++s) {
        for (int o = 0; o < 8; ++o) {
            if (palya[s][o] == 1) pont++;
        }
    }
    return pont;
}
int ReversiLogika::get_feher_pont() const {
    int pont = 0;
    for (int s = 0; s < 8; ++s) {
        for (int o = 0; o < 8; ++o) {
            if (palya[s][o] == 2) pont++;
        }
    }
    return pont;
}

bool ReversiLogika::szabalyos_lepes_e(int sor, int oszlop, int p_jatekos) const {
    if (sor < 0 || sor >= 8 || oszlop < 0 || oszlop >= 8 || palya[sor][oszlop] != 0) {
        return false;
    }
    int ellenfel = (p_jatekos == 1) ? 2 : 1;

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;

            int r = sor + dr;
            int c = oszlop + dc;
            bool talalt_ellenfel = false;

            while (r >= 0 && r < 8 && c >= 0 && c < 8 && palya[r][c] == ellenfel) {
                talalt_ellenfel = true;
                r += dr;
                c += dc;
            }
            if (talalt_ellenfel && r >= 0 && r < 8 && c >= 0 && c < 8 && palya[r][c] == p_jatekos) {
                return true;
            }
        }
    }
    return false;
}
