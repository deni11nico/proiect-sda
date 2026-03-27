#include "Atm.h"
#include <iostream>
#include <vector>
#include <utility>
#include <map>

using namespace std;

Atm::Atm() {
    tranzactiiOrdonateDupaData = new TranzactieMultime<Tranzactie>(cmpTranzactieData);
    tranzactiiOrdonateDupaSuma = new TranzactieMultime<Tranzactie>(cmpTranzactieSuma);
    tranzactiiOrdonateDupaBancnote = new TranzactieMultime<Tranzactie>(cmpTranzactieBancnote);
}

Atm::~Atm() {
    delete tranzactiiOrdonateDupaData;
    delete tranzactiiOrdonateDupaSuma;
    delete tranzactiiOrdonateDupaBancnote;
}

void Atm::init(Iterator<int> it)
{
    this->it = it;
}

void Atm::getSold()
{
    cout << "Sold ATM: ";
    it.first();
    while (it.valid())
    {
        int valoare = it.current_value();
        int numar = it.current_occurrences();
        if (numar > 0)
        {
            cout << numar << "x" << valoare;
            it.next();
            if (it.valid())
            {
                cout << ", ";
            }
        }
        else
        {
            it.next();
        }
    }
    cout << endl;
    cout << "Sold Total: " << getTotalBalance() << " lei" << endl;
}

void Atm::addBill(int value)
{
    Collection<int>& colection = it.getCollection();
    colection.add(value);
}

int Atm::getTotalBalance()
{
    int total = 0;
    it.first();
    while (it.valid())
    {
        int valoare = it.current_value();
        int numar = it.current_occurrences();
        total += valoare * numar;
        it.next();
    }
    return total;
}

vector<pair<int, int>> Atm::calculeazaBancnoteRetragere(int sum, bool &success)
{
    success = true;
    vector<pair<int, int>> bancnoteRetrase;

    if (sum <= 0)
    {
        cout << "Suma introdusa trebuie sa fie pozitiva!" << endl;
        success = false;
        return bancnoteRetrase;
    }

    if (sum > getTotalBalance())
    {
        cout << "Fonduri insuficiente in ATM!" << endl;
        success = false;
        return bancnoteRetrase;
    }

    map<int, int, greater<int>> availableBills;
    it.first();
    while (it.valid()) {
        int valoare = it.current_value();
        int count = it.current_occurrences();
        if (count > 0) {
            availableBills[valoare] = count;
        }
        it.next();
    }

    int remainingSum = sum;

    //folosim bancnotele in ordine mare>mica
    for (auto& bill : availableBills) {
        int billValue = bill.first;
        int& availableCount = bill.second;
        
        if (billValue <= remainingSum) {
            int neededCount = remainingSum / billValue;
            int useCount = min(neededCount, availableCount);
            
            if (useCount > 0) {
                bancnoteRetrase.push_back(make_pair(billValue, useCount));
                remainingSum -= billValue * useCount;
            }
        }
    }

    if (remainingSum > 0) {
        cout << "Nu se poate retrage exact suma de " << sum << " lei cu bancnotele disponibile!" << endl;
        success = false;
        bancnoteRetrase.clear();
        return bancnoteRetrase;
    }

    return bancnoteRetrase;
}

bool Atm::displayWithdrawal(int sum)
{
    bool success;
    vector<pair<int, int>> bancnoteRetrase = calculeazaBancnoteRetragere(sum, success);

    if (!success)
    {
        return false;
    }

    cout << "Bancnote ce vor fi retrase pentru suma de " << sum << " lei:" << endl;
    for (const auto &pereche : bancnoteRetrase)
    {
        cout << pereche.second << "x" << pereche.first << " ";
    }
    cout << endl;
    return true;
}

bool Atm::performWithdrawal(int sum)
{
    bool success;
    vector<pair<int, int>> bancnoteRetrase = calculeazaBancnoteRetragere(sum, success);

    if (!success)
    {
        return false;
    }

   
    //stergem bancnotele
    for (const auto &pereche : bancnoteRetrase)
    {
        int valoare = pereche.first;
        int utilizate = pereche.second;

        for (int i = 0; i < utilizate; i++)
        {
            Collection<int>& colection = it.getCollection();
            colection.remove(valoare);
        }
    }

    //cream tranzactia
    Tranzactie tranzactie(sum, bancnoteRetrase);
    tranzactiiOrdonateDupaData->add(tranzactie);
    tranzactiiOrdonateDupaSuma->add(tranzactie);
    tranzactiiOrdonateDupaBancnote->add(tranzactie);

    cout << "Bancnote retrase pentru suma de " << sum << " lei:" << endl;
    for (const auto &pereche : bancnoteRetrase)
    {
        cout << pereche.second << "x" << pereche.first << " ";
    }
    cout << endl;

    return true;
}

void Atm::afiseazaIstoricTranzactii(TipOrdonare tip)
{
    TranzactieMultime<Tranzactie>* colectie = nullptr;
    
    switch (tip) {
        case TipOrdonare::DUPA_DATA:
            colectie = tranzactiiOrdonateDupaData;
            cout << "\n===== ISTORIC TRANZACTII (SORTATE DUPA DATA) =====\n";
            break;
        case TipOrdonare::DUPA_SUMA:
            colectie = tranzactiiOrdonateDupaSuma;
            cout << "\n===== ISTORIC TRANZACTII (SORTATE DUPA SUMA) =====\n";
            break;
        case TipOrdonare::DUPA_BANCNOTE:
            colectie = tranzactiiOrdonateDupaBancnote;
            cout << "\n===== ISTORIC TRANZACTII (SORTATE DUPA NUMAR BANCNOTE) =====\n";
            break;
    }
    
    if (colectie->size() == 0)
    {
        cout << "Nu exista tranzactii in istoric!" << endl;
        cout << "===============================" << endl;
        return;
    }

    IteratorMultime<Tranzactie> it(*colectie);
    for (it.first(); it.valid(); it.next())
    {
        it.current_value().afiseazaDetalii();
    }
    
    cout << "===============================" << endl;
}