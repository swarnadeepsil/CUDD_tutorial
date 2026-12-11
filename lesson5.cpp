/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson5.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson5.exe

To See the Result:
./CUDD_tutorial/result/lesson5.exe

*/

#include <iostream>
#include "cuddObj.hh"

using namespace std;
int main() {
    Cudd mgr(0, 0); // 0 variables, 0 slots
    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable
    BDD C = mgr.bddVar(); // C is the third variable

    BDD F = A + B; // F = A | B
    BDD G = B + A; // G = B | A
    
    // CUDD uses a canonical BDD representation for a fixed variable ordering
    cout << "F == G: " << (F == G ? "True" : "False") << endl;
    
    BDD diff = F ^ G; // diff = F XOR G
    cout << "F == G using boolean equality: " << (diff.IsZero() ? "True" : "False") << endl;
    cout << "F == G using boolean equality: " << (diff.IsOne() ? "False" : "True") << endl;

    BDD H = A * (B + C); // H = A & (B | C)
    BDD I = (A * B) + (A * C); // I = (A & B) | (A & C)
    cout << "H == I: " << (H == I ? "True" : "False") << endl;

    // Intentionally create a different BDD for the same function
    BDD J = A * (B + C); // J = A & (B | C)
    BDD K = (A * B) + (B * C); // K = (A & B) | (B & C)
    cout << "J == K: " << (J == K ? "True" : "False") << endl;
    return 0;
}