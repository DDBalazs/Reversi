#ifndef REVERSILOGIKA_HPP
#define REVERSILOGIKA_HPP

#include <vector>
using namespace std;

class ReversiLogika {
protected:
    vector<vector<int>> palya;

public:
    ReversiLogika();
    int get_mezo(int sor, int oszlop) const;
};

#endif