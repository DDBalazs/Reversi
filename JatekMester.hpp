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
    void ref_grafika();

    public:
    JatekMester();
    ~JatekMester();
    void run();
};

#endif