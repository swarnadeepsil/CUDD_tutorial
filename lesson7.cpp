/* 
Cudd_Ref(node) means:
I am keeping this node; don't consider it disposable.

Cudd_RecursiveDeref(manager, node) means:
I am finished with this node.
*/
/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson7.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson7.exe

To See the Result:
./CUDD_tutorial/result/lesson7.exe

*/

#include <iostream>
#include "cuddObj.hh"

using namespace std;
int main(){
    Cudd mgr(0, 0); // 0 variables, 0 slots
    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable

    cout << "A: " << A << endl;
    cout << "B: " << B << endl;
    {
        // Create a new BDD C = A | B
        BDD C = A + B; // C = A | B
        cout << "Inside Scope" << endl;
        cout << "C: " << C << endl;
        cout << "Number of nodes in BDD for C = A | B: " << C.nodeCount() << endl;
    }
    cout << "Outside Scope" << endl;
    cout << "Number of nodes in BDD for A: " << A.nodeCount() << endl;
    cout << "Number of nodes in BDD for B: " << B.nodeCount() << endl;
    // C is out of Scope, automatically dereferenced, so we cannot access it here.
    // cout << "C: " << C << endl; // This will cause an error because C is out of scope
    // cout << "Number of nodes in BDD for C: " << C.nodeCount() << endl;

    
    return 0;
}