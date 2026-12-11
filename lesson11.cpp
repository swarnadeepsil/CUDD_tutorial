// Unique table
// Answers: "Does this BDD node already exist?" 
// Node sharing is used to reduce memory usage and improve efficiency. 
// If a node with the same variable and children already exists, the unique table returns a pointer to that existing node instead of creating a new one.

// Computed cache
// Answers: "Have I already computed this operation?"
// The computed cache stores the results of previously computed operations on BDD nodes. 
// If the same operation is requested again, the result can be retrieved from the cache instead of recomputing it, which saves time and resources.

/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson11.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson11.exe

To See the Result:
./CUDD_tutorial/result/lesson11.exe

*/

#include<iostream>
#include "cuddObj.hh"

using namespace std;
int main() {
    Cudd mgr(0, 0); // 0 variables, 0 slots

    BDD A = mgr.bddVar(); // A is the first variable
    BDD B = mgr.bddVar(); // B is the second variable

    BDD F1 = A * B; // F1 = A AND B
    BDD F2 = A * B; // F2 = A AND B

    cout << "F1 == F2: " << (F1 == F2) << endl;
    cout << "F1 node: " << F1.getNode() << endl;
    cout << "F2 node: " << F2.getNode() << endl;
    cout << "Notice that F1 and F2 are the same BDD node,\nwhich means they share the same memory location." << endl;
    
    // Statistics
    cout << "\nCUDD manager Statistics:" << endl;
    cout << "Soft limit for cache size: " << mgr.ReadMaxCache() << endl << "\n";
    // Print information about the CUDD manager, including the number of nodes in the unique table and computed cache
    mgr.info(); // Cudd_PrintInfo(mgr.getManager(), stdout);

    return 0;
}