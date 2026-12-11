// BDD Variable Ordering
// the variable ordering can dramatically change the size of the BDD.
// Index: The index identifies the variable.
// Ordering: The current variable order determines where that variable appears in the BDD.
// CUDD can automatically try to find a better ordering.

/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson8.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson8.exe

To See the Result:
./CUDD_tutorial/result/lesson8.exe
*/

#include <iostream>
#include "cuddObj.hh"
using namespace std;
int main(){
    Cudd mgr(0,0); // 0 variables, 0 slots
    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable
    BDD C = mgr.bddVar(); // C is the third variable
    BDD D = mgr.bddVar(); // D is the fourth variable

    // Print the BDDs and their node indices
    cout << "A: " << A << endl;
    cout << "B: " << B << endl;
    cout << "C: " << C << endl;
    cout << "D: " << D << endl;
    // node Index
    cout << A.NodeReadIndex() << endl; // 0
    cout << B.NodeReadIndex() << endl; // 1
    cout << C.NodeReadIndex() << endl; // 2
    cout << D.NodeReadIndex() << endl; // 3

    // Function
    BDD F = A * B + C * D; // F = (A AND B) OR (C AND D)
    cout << "F: " << F << endl;

    cout << "Before reordering\n";
    cout << "------------------\n";
    cout << "BDD nodes: " << F.nodeCount() << endl; 

    cout << "Variable ordering: " << endl;
    cout << "ReadSize: " << mgr.ReadSize() << endl;

    for (int i = 0; i < mgr.ReadSize(); i++) {
        cout << "Variable " << "x" << i << " index: " 
        << mgr.ReadPerm(i) // Returns the current position of variable i
        << endl;
    }

    // Explicit dynamic reordering
    cout << "Reordering BDDs\n";

    mgr.ReduceHeap(CUDD_REORDER_SIFT); // CUDD_REORDER_SIFT is a reordering method, 
                                        // It tries to find a better variable ordering to reduce the size of the BDD.
    
    cout << "After reordering\n";
    cout << "------------------\n";
    
    cout << "BDD nodes: " << F.nodeCount() << endl;
    cout << "Variable ordering: " << endl;
    
    cout << "ReadSize: " << mgr.ReadSize() << endl;
    
    for (int i = 0; i < mgr.ReadSize(); i++) {
        cout << "Variable " << "x" << i << " index: " 
        << mgr.ReadPerm(i) // Returns the current position of variable i
        << endl;
    }

    cout << "Current variable ordering: " << endl;
    for (int i = 0; i < mgr.ReadSize(); i++) {
        cout << "Variable of index " << i << " is: " 
        << "x" << mgr.ReadInvPerm(i) // Returns the variable whose current position is i
        << endl;
    }
    return 0;

}

// want CUDD to automatically reorder while you build/manipulate BDDs, use:
/*
mgr.AutodynEnable(CUDD_REORDER_SIFT); // Start automatic dynamic reordering using the SIFT method

BDD F = (A * B) + (C * D); // Build/manipulate BDDs as usual

mgr.AutodynDisable(); // Stop automatic dynamic reordering
*/