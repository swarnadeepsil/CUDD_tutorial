/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson1.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson1.exe

To See the Result:
"terminal.integrated.profiles.windows": {
  "MSYS2 UCRT64": {
    "path": "C:\\msys64\\usr\\bin\\bash.exe",
    "args": ["--login", "-i"],
    "env": {
      "MSYSTEM": "UCRT64",
      "CHERE_INVOKING": "1"
    }
  }
},
"terminal.integrated.defaultProfile.windows": "MSYS2 UCRT64"

*/

#include <iostream>
#include "cuddObj.hh"

using namespace std;

int main (){
    // S1: Intialize CUDD manager
    Cudd mgr(0,0); // 0 variables, 0 slots

    // S2: Create BDD variables
    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable
    

    // S3: Create BDD for the function F = A AND B
    BDD F = A * B; // F = A & B

    // S4: Print the BDD
    cout << "Number of nodes in BDD for F = A & B: " << F.nodeCount() << endl;
    cout << "Number of variables :" << mgr.ReadSize() <<  endl;
    cout << "Index of A: " << A.NodeReadIndex() << endl;
    cout << "Index of B: " << B.NodeReadIndex() << endl;
    cout << "Index of F: " << F.NodeReadIndex() << endl;
    


    return 0;
}