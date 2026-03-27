#ifndef TRANZACTIE_H
#define TRANZACTIE_H

#include <vector>
#include <utility>
#include <ctime>

using namespace std;

class Tranzactie
{
private:
    static int nextId;
    int idTranzactie;
    int suma;
    vector<pair<int, int>> bancnote;
    time_t dataOra;

public:
    Tranzactie() = default;
    Tranzactie(int suma, const vector<pair<int, int>> &bancnote);

    int getId() const;
    int getSuma() const;
    const vector<pair<int, int>> &getBancnote() const;
    time_t getDataOra() const;
    int getNumarTotalBancnote() const;
    void afiseazaDetalii() const;
};

//sortari
bool cmpTranzactieData(const Tranzactie& t1, const Tranzactie& t2);
bool cmpTranzactieSuma(const Tranzactie& t1, const Tranzactie& t2);
bool cmpTranzactieBancnote(const Tranzactie& t1, const Tranzactie& t2);

#endif // TRANZACTIE_H