#include <iostream>
#include <fstream>
#include <cassert>
#include "SortedList.h"
using namespace std;
using namespace SortedDS;

ofstream logFile("log.txt");

void log(const string& msg) {
    cout   << msg << endl;
    logFile << msg << endl;
}

int passed = 0;
int failed = 0;

void check(const string& label, bool condition) {
    string result = condition ? "[PASS] " : "[FAIL] ";
    log(result + label);
    if (condition) passed++;
    else           failed++;
}


void test1() {
    log("\nTest1 - Naujas sarasas yra tuscias");
    SortedList s;
    check("isEmpty() == true",  s.isEmpty());
    check("getSize() == 0",     s.getSize() == 0);
}

void test2() {
    log("\nTest2 - Idejimas issauga surusiuota tvarka");
    SortedList s;
    s += 30;
    s += 10;
    s += 50;
    s += 20;
    check("10 yra pozicijoje 0", s[10] == 0);
    check("20 yra pozicijoje 1", s[20] == 1);
    check("30 yra pozicijoje 2", s[30] == 2);
    check("50 yra pozicijoje 3", s[50] == 3);
    check("dydis == 4",          s.getSize() == 4);
}

void test3() {
    log("\nTest3 - Trinimas veikia");
    SortedList s;
    s += 10; s += 20; s += 30;
    s -= 20;
    check("20 istrinta (nerasta)", s[20] == -1);
    check("10 liko pozicijoje 0",  s[10] == 0);
    check("30 liko pozicijoje 1",  s[30] == 1);
    check("dydis == 2",            s.getSize() == 2);
}

void test4() {
    log("\nTest4 - Keitimas veikia");
    SortedList s;
    s += 10; s += 20; s += 30;
    s *= {20, 25};
    check("20 dingo",  s[20] == -1);
    check("25 atsirado", s[25] != -1);
    check("sarasas issurusiuotas", s[10] < s[25] && s[25] < s[30]);
}

void test5() {
    log("\nTest5 - Isvalymas veikia");
    SortedList s;
    s += 1; s += 2; s += 3;
    !s;
    check("isEmpty po isvalymo", s.isEmpty());
    check("dydis == 0",          s.getSize() == 0);
}

void test6() {
    log("\nTest6 - Palyginimas");
    SortedList a, b;
    a += 1; a += 2; a += 3;
    b += 1; b += 2; b += 3;
    check("a == b",   a == b);
    check("!(a != b)", !(a != b));
    b += 4;
    check("a != b po b+=4", a != b);
    check("a < b",  a < b);
    check("b > a",  b > a);
    check("a <= b", a <= b);
    check("b >= a", b >= a);
}

void test7() {
    log("\nTest7 - Kopijavimas");
    SortedList a;
    a += 5; a += 3; a += 8;
    SortedList b(a);
    check("kopija lygi originalui", a == b);
    b += 1;
    check("kopija nepriklausoma",   a != b);
    check("originalas nepakito",    a.getSize() == 3);
}

void test8() {
    log("\nTest8 - Klaidos: trinimas kai nera");
    SortedList s;
    s += 5;
    bool klaida = false;
    try { s -= 99; }
    catch (const invalid_argument&) { klaida = true; }
    check("invalid_argument ismesta", klaida);
}

void test9() {
    log("\nTest9 - Klaidos: keitimas kai nera");
    SortedList s;
    s += 5;
    bool klaida = false;
    try { s *= {99, 1}; }
    catch (const invalid_argument&) { klaida = true; }
    check("invalid_argument ismesta", klaida);
}

void test10() {
    log("\nTest10 - DuplicateException");
    bool klaida = false;
    try { throw DuplicateException(); }
    catch (const DuplicateException&) { klaida = true; }
    check("DuplicateException ismesta ir pagauta", klaida);
}

int main() {

    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    test7();
    test8();
    test9();
    test10();

    log("Rezultatai: " + to_string(passed) + " pass, " + to_string(failed) + " fail");

    logFile.close();
    return (failed == 0) ? 0 : 1;
}
