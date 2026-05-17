#ifndef MEZOWIGET_HPP
#define MEZOWIGET_HPP

#include "Widget.hpp"
using namespace genv;

class MezoWidget : public Widget {
protected:
    int _sor;
    int _oszlop;
    int _allapot;
    bool _szabalyos_lepes;

public:
    MezoWidget(int x, int y, int sx, int sy, int sor, int oszlop);

    virtual void draw() const override;
    virtual void handle(event ev) override;

    void set_allapot(int a);
    int get_allapot() const;

    int get_sor() const {
        return _sor;
    }
    int get_oszlop() const {
        return _oszlop;
    }
    void set_szabalyos_lepes(bool sz);
};

#endif