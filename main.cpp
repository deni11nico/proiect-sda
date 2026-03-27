#include <iostream>
#include "Menu.h"
#include <algorithm>

using namespace std;

//sortare bancnote in ordine
void sortCollection(Collection<int>& c) {
    Collection<int> sorted;
    Collection<int> original = c;
    Iterator<int> it;
    it.init(original);
    
    vector<int> values;
    it.first();
    while (it.valid()) {
        values.push_back(it.current_value());
        it.next();
    }
    
    sort(values.begin(), values.end(), greater<int>());
    
    for (int val : values) {
        int count = original.nrOcurencies(val);
        for (int i = 0; i < count; i++) {
            sorted.add(val);
        }
    }
    
    c = sorted;
}

int main()
{
    Menu menu;
    Collection<int> c;
    Iterator<int> it;
    Atm atm;

    int bancnote[] = {200, 200, 200, 200, 100, 100, 100, 100, 100, 50, 10, 10, 10, 5, 5, 5, 5, 5, 5, 5, 1, 1};
    for (int i = 0; i < sizeof(bancnote) / sizeof(bancnote[0]); i++)
        c.add(bancnote[i]);

    sortCollection(c);

    cout << "Bancnote unice: " << c.uniqueSize() << ", Total bancnote: " << c.size() << endl;

    it.init(c);
    atm.init(it);
    menu.init(atm);

    return 0;
}
