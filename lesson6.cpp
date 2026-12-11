// Verify Full Adder
/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson6.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson6.exe

To See the Result:
./CUDD_tutorial/result/lesson6.exe

*/
#include <iostream>
#include "cuddObj.hh"
using namespace std;
int main (){
    Cudd mgr(0,0); // 0 variables, 0 slots
    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable
    BDD Cin = mgr.bddVar(); // Cin is the third variable

    // Specification of Full Adder
    BDD Sum  = A ^ B ^ Cin; // Sum = A XOR B XOR Cin
    BDD Cout = (A * B) + (B * Cin) + (A * Cin); // Cout = (A & B) | (B & Cin) | (A & Cin)

    // Implementation of Full Adder using two half adders
    BDD S1 = A ^ B; // S1 = A XOR B
    BDD C1 = A * B; // C1 = A & B

    BDD SumImpl = S1 ^ Cin; // SumImpl = S1 XOR Cin  : Final Sum
    BDD C2 = S1 * Cin; // C2 = S1 & Cin

    BDD CoutImp = C1 + C2; // CoutImp = C1 | C2  :Final Carry
    
    // Verify the equivalence of the specification and implementation
    bool sumEqual = (Sum == SumImpl);
    bool coutEqual = (Cout == CoutImp);
    cout << "Sum == SumImpl: " << (sumEqual ? "True" : "False") << endl;
    cout << "Cout == CoutImp: " << (coutEqual ? "True" : "False") << endl;
    cout << "Overall Full Adder Verification: " << ((sumEqual && coutEqual) ? "True" : "False") << endl;

    // Intentionally adding bug
    cout << endl << "Introducing a bug in the implementation..." << endl;
    CoutImp = C1 * C2; // CoutImp = C1 & C2  :Buggy Final Carry

    // Verify the equivalence of the specification and implementation
    sumEqual = (Sum == SumImpl);
    coutEqual = (Cout == CoutImp);
    cout << "Sum == SumImpl: " << (sumEqual ? "True" : "False") << endl;
    cout << "Cout == CoutImp: " << (coutEqual ? "True" : "False") << endl;
    cout << "Overall Full Adder Verification: " << ((sumEqual && coutEqual) ? "True" : "False") << endl;
    return 0;

}