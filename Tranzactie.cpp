#include "Tranzactie.h"
#include <iostream>
#include <ctime>
#include <iomanip>

using namespace std;

int Tranzactie::nextId = 1;

Tranzactie::Tranzactie(int suma, const vector<pair<int, int>> &bancnote)
{
    this->idTranzactie = nextId++;
    this->suma = suma;
    this->bancnote = bancnote;
    this->dataOra = time(nullptr);
}

int Tranzactie::getId() const
{
    return this->idTranzactie;
}

int Tranzactie::getSuma() const
{
    return this->suma;
}

const vector<pair<int, int>> &Tranzactie::getBancnote() const
{
    return this->bancnote;
}

time_t Tranzactie::getDataOra() const
{
    return this->dataOra;
}

int Tranzactie::getNumarTotalBancnote() const
{
    int total = 0;
    for (const auto &pereche : bancnote) {
        total += pereche.second;
    }
    return total;
}

void Tranzactie::afiseazaDetalii() const
{
    cout << "ID Tranzactie: " << this->idTranzactie << endl;
    cout << "Data/Ora: ";
    
    tm *timeInfo = localtime(&dataOra);
    char buffer[80];
    strftime(buffer, 80, "%d-%m-%Y %H:%M:%S", timeInfo);
    cout << buffer << endl;
    
    cout << "Suma: " << this->suma << " lei" << endl;
    cout << "Bancnote retrase: ";

    for (size_t i = 0; i < this->bancnote.size(); i++)
    {
        cout << this->bancnote[i].second << "x" << this->bancnote[i].first;
        if (i < this->bancnote.size() - 1)
        {
            cout << ", ";
        }
    }
    cout << endl;
    cout << "Numar total bancnote: " << getNumarTotalBancnote() << endl;
    cout << "------------------------------" << endl;
}

bool cmpTranzactieData(const Tranzactie& t1, const Tranzactie& t2) {
    time_t date1 = t1.getDataOra();
    time_t date2 = t2.getDataOra();
    
    if (date1 != date2) {
        return date1 < date2; //sortare dupa data
    }
    
    return t1.getId() < t2.getId();
}

bool cmpTranzactieSuma(const Tranzactie& t1, const Tranzactie& t2) {
    int sum1 = t1.getSuma();
    int sum2 = t2.getSuma();
    
    if (sum1 != sum2) {
        return sum1 > sum2; //sortare dupa valoare
    }
    
    return t1.getId() < t2.getId();
}

bool cmpTranzactieBancnote(const Tranzactie& t1, const Tranzactie& t2) {
    int bills1 = t1.getNumarTotalBancnote();
    int bills2 = t2.getNumarTotalBancnote();
    
    if (bills1 != bills2) {
        return bills1 > bills2; //sortare dupa frecventa
    }
    
    return t1.getId() < t2.getId();
}