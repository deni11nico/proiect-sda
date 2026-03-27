#ifndef MENU_H
#define MENU_H

#include "Atm.h"

class Menu
{
private:
    Atm atm;

public:
    void init(Atm &atm);
    void loopMenu();
    void displayMenu();
    void adaugaBani();
    void retrageBani();
    void afiseazaIstoricTranzactii();
};

#endif // MENU_H