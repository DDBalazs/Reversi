#ifndef REVERSILOGIKA_HPP
#define REVERSILOGIKA_HPP

#include <vector>
using namespace std;

class ReversiLogika {
protected:
    vector<vector<int>> palya;
    int jakos;

public:
    ReversiLogika();
    int get_mezo(int sor, int oszlop) const;

    void console_draw() const;
    bool lepes(int sor, int oszlop);
    bool jatek_vege;

    bool tud_e_lepni(int p_player) const;
    int get_fekete_pont() const;
    int get_feher_pont() const;

    int get_jelenlegi_jatekos() const {return jakos;};
    bool szabalyos_lepes_e(int sor, int oszlop, int p_player) const;
};

#endif