/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson2.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson2.exe

To See the Result:
./CUDD_tutorial/result/lesson2.exe

*/
#include <iostream>
#include "cuddObj.hh"

using namespace std;
int main() {
    // S1: Intialize CUDD manager
    Cudd mgr(0, 0); // 0 variables, 0 slots

    // S2: Create BDD variables
    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable

    // S3: Create BDD for the functions
    BDD F1 = A * B; // F1 = A & B
    BDD F2 = A + B; // F2 = A | B
    BDD F3 = !A;    // F3 = ~A
    BDD F4 = A ^ B; // F4 = A XOR B

    // S4: Print the BDDs
    cout << "Number of nodes in BDD for F1 = A & B: " << F1.nodeCount() << endl;
    cout << "AND: " << (F1 == (A * B) ? "PASS" : "FAIL") << endl;
    cout << "Number of nodes in BDD for F2 = A | B: " << F2.nodeCount() << endl;
    cout << "OR: " << (F2 == (A + B) ? "PASS" : "FAIL") << endl;
    cout << "Number of nodes in BDD for F3 = ~A: " << F3.nodeCount() << endl;
    cout << "NOT: " << (F3 == (!A) ? "PASS" : "FAIL") << endl;
    cout << "Number of nodes in BDD for F4 = A XOR B: " << F4.nodeCount() << endl;
    cout << "XOR: " << (F4 == (A ^ B) ? "PASS" : "FAIL") << endl;

    return 0;
}