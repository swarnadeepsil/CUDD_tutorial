// Build and Verify an RCA
/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson9.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson9.exe

To See the Result:
./CUDD_tutorial/result/lesson9.exe
*/

#include <iostream>
#include "cuddObj.hh"

using namespace std;
int main() {
    Cudd mgr (0,0); // 0 variables, 0 slots

    const int N = 4; // Number of bits for the RCA

    BDD A[N];
    BDD B[N];

    // Create BDD variables for A and B
    for (int i = 0; i < N; i++)
    {
        A[i] = mgr.bddVar(); // A[i] is the i-th variable of A
        B[i] = mgr.bddVar(); // B[i] is the i-th variable of B
    }
    BDD Cin = mgr.bddVar(); // Cin is the carry-in variable

    // Implementation

    BDD S_impl[N]; // Sum bits
    BDD C_impl[N+1]; // Carry bits

    C_impl[0] = Cin; // Initial carry-in

    mgr.AutodynEnable(CUDD_REORDER_SIFT); // Start automatic dynamic reordering using the SIFT method
    for (int i = 0; i< N; i++)
    {
        S_impl[i] = A[i] ^ B[i] ^ C_impl[i]; // Sum bit: S = A XOR B XOR Cin
        C_impl[i+1] = (A[i] * B[i]) + (C_impl[i] * A[i]) + (C_impl[i] * B[i]); // Carry-out: Cout = (A AND B) OR (Cin AND (A XOR B))
    }
    mgr.AutodynDisable(); // Stop automatic dynamic reordering

    // Specification
    BDD S_spec[N]; // Sum bits
    BDD C_spec[N+1]; // Carry bits

    C_spec[0] = Cin; // Initial carry-in

    mgr.AutodynEnable(CUDD_REORDER_SIFT);
    for (int i = 0; i < N; i++)
    {
        BDD P = A[i] ^ B[i]; // Propagate: P = A XOR B

        S_spec[i] =  P ^ C_spec[i]; // Sum bit: S = P XOR Cin
        C_spec[i+1] = (A[i] * B[i]) + (C_spec[i] * P); // Carry-out: Cout = (A AND B) OR (Cin AND P)
    }
    mgr.AutodynDisable(); // Stop automatic dynamic reordering

    // Verification
    bool pass = true; // Flag to indicate if the implementation matches the specification

    for (int i = 0; i < N; i++)
    {
        // Compare sum bits
        if (S_impl[i] != S_spec[i]) // Compare sum bits
        {
            cout << "Mismatch in sum bit " << i << endl;
            pass = false;
        }
        else
        {
            cout << "S" << i << " :PASS" << " | ";
        }

        // Compare carry bits
        if (C_impl[i+1] != C_spec[i+1]) // Compare carry bits
        {
            cout << "Mismatch in carry bit " << i+1 << endl;
            pass = false;
        }
        else
        {
            cout << "C" << i+1 << " :PASS" << endl;
        }
    }
     
    if (pass)
    {
        cout << "PASS: Implementation matches the specification." << endl;
    }
    else
    {
        cout << "FAIL: Implementation does not match the specification." << endl;
    }

    return 0;


}