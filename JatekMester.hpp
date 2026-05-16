#ifndef JATEKMESTER_HPP
#define JATEKMESTER_HPP

#include "graphics.hpp"
#include "Widget.hpp"
#include "ReversiLogika.hpp"
#include "vector"
#include "string"
using namespace std;

class JatekMester {

    protected:
    vector<Widget*> widgets;
    ReversiLogika logika;
    int XX, YY;

    public:
    JatekMester();
    void run();
};

#endif