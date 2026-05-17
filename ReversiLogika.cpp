#include "ReversiLogika.hpp"

using namespace std;

ReversiLogika::ReversiLogika() {
    palya = vector<vector<int>>(8 , vector<int>(8 , 0 ));

    palya[3][3] = 2;
    palya[4][4] = 2;
    palya[3][4] = 1;
    palya[4][3] = 1;
}

int ReversiLogika::get_mezo(int sor, int oszlop) const {
    if (sor >= 0 && sor < 8 && oszlop >= 0 && oszlop < 8) {
        return palya[sor][oszlop];
    }
    return 0;
}
