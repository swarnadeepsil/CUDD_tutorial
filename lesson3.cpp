/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson3.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson3.exe

To See the Result:
./CUDD_tutorial/result/lesson3.exe

*/
#include <iostream>
#include "cuddObj.hh"

using namespace std;

int main(){
    // S1: Initialize CUDD manager
    Cudd mgr (0, 0); // 0 variables, 0 slots

    // S2: Create BDD variables
    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable

    // Verify De Morgan's Law: ~(A & B) == ~A | ~B
    // Implementation 1
    BDD lhs1 = !(A * B); // lhs = ~(A & B)
    // Specification 1
    BDD rhs1 = !A + !B; // rhs = ~A | ~B

    // Verify XOR: A XOR B == (A & ~B) | (~A & B)
    // Implementation 2
    BDD lhs2 = A ^ B; // lhs = A XOR B
    // Specification 2
    BDD rhs2 = (!A * B) + (A * !B); // rhs = (A & ~B) | (~A & B)



    // Check if the implementation is equivalent to the specification
    cout << "De Morgan's Law: Are the BDDs equivalent? " << (lhs1 == rhs1 ? "YES" : "NO") << endl;
    cout << "XOR: Are the BDDs equivalent? " << (lhs2 == rhs2 ? "YES" : "NO") << endl;

    return 0;
}