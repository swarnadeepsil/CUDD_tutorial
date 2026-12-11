/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson4.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson4.exe

To See the Result:
./CUDD_tutorial/result/lesson4.exe

*/
#include <iostream>
#include "cuddObj.hh"

using namespace std;

int main(){
    // S1: Initialize CUDD manager 
    Cudd mgr(0, 0); // 0 variables, 0 slots

    // S2: Create BDD variables
    BDD S = mgr.bddVar(); // S is the first variable
    BDD D0 = mgr.bddVar(); // D0 is the second variable
    BDD D1 = mgr.bddVar(); // D1 is the third variable
    BDD A = mgr.bddVar(); // A is the fourth variable
    BDD B = mgr.bddVar(); // B is the fifth variable

    cout << "Mux using ITE and Boolean expression" << endl;
    // Mux using ITE
    BDD Y1 = S.Ite(D1, D0); // Y1 = S ? D1 : D0
    // Mux using Boolean expression
    BDD Y2 = (!S * D0) + (S * D1); // Y2 = (~S & D0) | (S & D1)

    cout << "Number of nodes in BDD for Y1 = S ? D1 : D0: " << Y1.nodeCount() << endl;
    cout << "Number of nodes in BDD for Y2 = (~S & D0) | (S & D1): " << Y2.nodeCount() << endl;
    cout << "Are the BDDs equivalent? " << (Y1 == Y2 ? "YES" : "NO") << endl;

    cout << "AND, OR, NOT using ITE and Boolean expression" << endl;
    BDD zero = mgr.bddZero(); // constant 0
    BDD one = mgr.bddOne(); // constant 1

    BDD and1 = A.Ite(B, zero); // A & B
    BDD and2 = A * B; // A & B

    BDD or1 = A.Ite(one, B); // A | B
    BDD or2 = A + B; // A | B

    BDD not1 = A.Ite(zero, one); // ~A
    BDD not2 = !A; // ~A

    cout << "AND: " << (and1 == and2) << endl;
    cout << "OR : " << (or1 == or2) << endl;
    cout << "NOT: " << (not1 == not2) << endl;

    return 0;
}