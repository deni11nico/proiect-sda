#include "Menu.h"
#include <iostream>

using namespace std;

void Menu::init(Atm &atm)
{
    this->atm = atm;
    this->loopMenu();
}

void Menu::loopMenu()
{
    while (true)
    {
        displayMenu();
        int optiune;
        cout << "> ";
        cin >> optiune;
        switch (optiune)
        {
        case 1:
            adaugaBani();
            break;
        case 2:
            retrageBani();
            break;
        case 3:
            afiseazaIstoricTranzactii();
            break;
        case 0:
            cout << "La revedere!" << endl;
            return;
        default:
            cout << "Optiune invalida!" << endl;
            break;
        }
    }
}

void Menu::displayMenu()
{
    cout << "\n====== MENIU ATM ======\n";
    atm.getSold();
    cout << "1. Adauga bancnote in ATM\n";
    cout << "2. Retrage bani\n";
    cout << "3. Afiseaza istoric tranzactii\n";
    cout << "0. Iesire\n";
    cout << "=======================\n";
}

void Menu::adaugaBani()
{
    int valoare;
    cout << "Introduceti valoarea bancnotei: ";
    cin >> valoare;

    if (valoare <= 0)
    {
        cout << "Valoarea bancnotei trebuie sa fie pozitiva!" << endl;
        return;
    }

    if (valoare != 1 && valoare != 5 && valoare != 10 && valoare != 50 && valoare != 100 && valoare != 200)
    {
        cout << "Valoarea bancnotei trebuie sa fie 1, 5, 10, 50, 100 sau 200!" << endl;
        return;
    }

    atm.addBill(valoare);
}

void Menu::retrageBani()
{
    int suma;
    cout << "Introduceti suma de retras: ";
    cin >> suma;

    if (!atm.displayWithdrawal(suma))
        return;

    char raspuns;
    cout << "Doriti sa continuati cu retragerea? (y/n): ";
    cin >> raspuns;

    if (raspuns == 'y' || raspuns == 'Y')
    {
        if (atm.performWithdrawal(suma))
        {
            cout << "Retragere efectuata cu succes!" << endl;
        }
        else
        {
            cout << "Retragerea nu a putut fi efectuata." << endl;
        }
    }
    else
    {
        cout << "Retragere anulata." << endl;
    }
}

void Menu::afiseazaIstoricTranzactii()
{
    cout << "\n====== OPTIUNI AFISARE TRANZACTII ======\n";
    cout << "1. Afisare tranzactii dupa data\n";
    cout << "2. Afisare tranzactii dupa suma\n";
    cout << "3. Afisare tranzactii dupa numarul bancnotelor\n";
    cout << "0. Inapoi la meniul principal\n";
    
    int optiune;
    cout << "> ";
    cin >> optiune;
    
    switch (optiune)
    {
    case 1:
        atm.afiseazaIstoricTranzactii(TipOrdonare::DUPA_DATA);
        break;
    case 2:
        atm.afiseazaIstoricTranzactii(TipOrdonare::DUPA_SUMA);
        break;
    case 3:
        atm.afiseazaIstoricTranzactii(TipOrdonare::DUPA_BANCNOTE);
        break;
    case 0:
        return;
    default:
        cout << "Optiune invalida!" << endl;
        break;
    }
}