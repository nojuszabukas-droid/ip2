#include <iostream>
#include "SortedList.h"
using namespace std;
using namespace SortedDS;

int main() {

    SortedList s;
    cout << "\nIdedame: 30, 10, 50, 20, 40" << endl;
    s += 30;
    s += 10;
    s += 50;
    s += 20;
    s += 40;
    cout << s.toString() << endl;

    cout << "\nIeskome 20 -> pozicija: " << s[20] << endl;
    cout << "Ieskome 99 -> pozicija: " << s[99] << endl;

    cout << "\nTriname 30" << endl;
    s -= 30;
    cout << s.toString() << endl;

    cout << "\nKeiciam 20 i 25" << endl;
    s *= {20, 25};
    cout << s.toString() << endl;

    cout << "\nKeiciam 40 i 45" << endl;
    s %= {40, 45};
    cout << s.toString() << endl;

    cout << "\nKopijuojame sarasa" << endl;
    SortedList kopija(s);
    cout << "Kopija: " << kopija.toString() << endl;

    cout << "\nPalyginimas:" << endl;
    cout << "s == kopija : " << (s == kopija) << endl;
    cout << "s != kopija : " << (s != kopija) << endl;
    kopija += 1;
    cout << "Po kopija += 1:" << endl;
    cout << "s < kopija  : " << (s < kopija)  << endl;
    cout << "s > kopija  : " << (s > kopija)  << endl;

    cout << "\nIsvalome sarasa" << endl;
    !s;
    cout << s.toString() << endl;
    cout << "isEmpty: " << s.isEmpty() << endl;

    cout << "\nBandom istrinti is tuščio saraso:" << endl;
    try {
        s -= 5;
    } catch (const invalid_argument& e) {
        cout << "Klaida: " << e.what() << endl;
    }

    cout << "\nBandom ideti pasikartojanti skaiciu (DuplicateException):" << endl;
    try {
        SortedList unikali;
        unikali += 5;
        if (unikali[5] != -1)
            throw DuplicateException();
    } catch (const DuplicateException& e) {
        cout << "Klaida: " << e.what() << endl;
    }
    return 0;
}
