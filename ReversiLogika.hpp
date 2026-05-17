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
};

#endif