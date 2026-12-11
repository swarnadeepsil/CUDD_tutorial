// BDD Traversal Example

/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
-I/c/msys64/home/User/cudd/cudd \
-I/c/msys64/home/User/cudd \
-I/c/msys64/home/User/cudd/st \
-I/c/msys64/home/User/cudd/mtr \
-I/c/msys64/home/User/cudd/epd \
./CUDD_tutorial/lesson10.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson10.exe

To See the Result:
./CUDD_tutorial/result/lesson10.exe
*/

#include <iostream>



#include "cuddObj.hh"
#include "cuddInt.h"

using namespace std;


// ============================================================
// Recursive BDD traversal
// ============================================================

void printBDD(DdManager *mgr, DdNode *node, int level = 0) 
{
    // Indentation
    for (int i = 0; i < level; i++)
        cout << "  ";


    // --------------------------------------------------------
    // Terminal node
    // --------------------------------------------------------

    if (Cudd_IsConstant(node)) // Check if the node is a terminal node (constant)
    {
        if (node == Cudd_ReadOne(mgr)) // Check if the terminal node is 1 (true)
            cout << "Terminal: 1" << endl;
        else
            cout << "Terminal: 0" << endl;

        return;
    }


    // --------------------------------------------------------
    // Non-terminal node
    // --------------------------------------------------------

    cout << "Variable index: "
         << node->index // Print the variable index of the non-terminal node, C++ pointer to the DdNode
         << endl;


    // --------------------------------------------------------
    // ELSE branch
    // --------------------------------------------------------

    for (int i = 0; i < level; i++)
        cout << "  ";

    cout << "ELSE (0):" << endl;

    printBDD(mgr, Cudd_E(node), level + 1); // Cudd_E(node) returns the ELSE child of the node, 
                                            // which is the child corresponding to the variable being false (0)


    // --------------------------------------------------------
    // THEN branch
    // --------------------------------------------------------

    for (int i = 0; i < level; i++)
        cout << "  ";

    cout << "THEN (1):" << endl;

    printBDD(mgr, Cudd_T(node), level + 1); // Cudd_T(node) returns the THEN child of the node, 
                                            // which is the child corresponding to the variable being true (1)
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // Step 1: CUDD manager
    // --------------------------------------------------------

    Cudd mgr(0, 0);


    // --------------------------------------------------------
    // Step 2: Create variables
    // --------------------------------------------------------

    BDD A = mgr.bddVar();
    BDD B = mgr.bddVar();


    // --------------------------------------------------------
    // Step 3: Create Boolean function
    // --------------------------------------------------------

    BDD F = A * B;


    // --------------------------------------------------------
    // Step 4: Basic BDD information
    // --------------------------------------------------------

    cout << "==================================" << endl;
    cout << "BDD for F = A AND B" << endl;
    cout << "==================================" << endl;

    cout << "Number of nodes: "
         << F.nodeCount()
         << endl;

    cout << "Top variable index: "
         << F.NodeReadIndex()
         << endl;


    // --------------------------------------------------------
    // Step 5: Access internal CUDD node
    // --------------------------------------------------------

    DdNode *root = F.getNode();

    cout << "\nRoot node index: "
         << root->index
         << endl;


    // --------------------------------------------------------
    // Step 6: Root children
    // --------------------------------------------------------

    DdNode *E = Cudd_E(root); // Get the ELSE child of the root node
    DdNode *T = Cudd_T(root); // Get the THEN child of the root node

    cout << "\nELSE child is constant: "
         << (Cudd_IsConstant(E) ? "YES" : "NO")
         << endl;

    cout << "THEN child is constant: "
         << (Cudd_IsConstant(T) ? "YES" : "NO")
         << endl;


    // --------------------------------------------------------
    // Step 7: Traverse BDD
    // --------------------------------------------------------

    cout << "\n==================================" << endl;
    cout << "BDD Traversal" << endl;
    cout << "==================================" << endl;

    printBDD(F.manager(), root);


    return 0;
}