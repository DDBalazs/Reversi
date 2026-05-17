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
}

bool ReversiLogika::lepes(int sor, int oszlop) {
    if (sor >=0 && sor < 8 && oszlop >= 0 && oszlop <8 && palya[sor][oszlop] == 0) {
        palya[sor][oszlop] = jakos;

        jakos = (jakos == 1) ? 2 : 1;
        return true;
    }
    return false;
}
