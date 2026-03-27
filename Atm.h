#ifndef ATM_H
#define ATM_H

#include "Iterator.h"
#include "Tranzactie.h"
#include "TranzactieMultime.h"
#include "IteratorMultime.h"
#include <vector>

using namespace std;

enum class TipOrdonare {
    DUPA_DATA,
    DUPA_SUMA,
    DUPA_BANCNOTE
};

class Atm
{
private:
    Iterator<int> it;
    TranzactieMultime<Tranzactie>* tranzactiiOrdonateDupaData;
    TranzactieMultime<Tranzactie>* tranzactiiOrdonateDupaSuma;
    TranzactieMultime<Tranzactie>* tranzactiiOrdonateDupaBancnote;

    vector<pair<int, int>> calculeazaBancnoteRetragere(int sum, bool &success);

public:
    Atm();  // Constructor
    ~Atm();  // Destructor
    
    void init(Iterator<int> it);
    void getSold();
    void addBill(int value);
    int getTotalBalance();
    bool displayWithdrawal(int sum);
    bool performWithdrawal(int sum);
    void afiseazaIstoricTranzactii(TipOrdonare tip = TipOrdonare::DUPA_DATA);
};

#endif // ATM_H