/*
============================================================
Lesson 13 - BDD Scalability Analysis
============================================================

Compile:

g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson13_scalability.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson13_scalability.exe


Run:

./CUDD_tutorial/result/lesson13_scalability.exe


Output:

./CUDD_tutorial/result/alu_scalability.csv

============================================================
*/

// To plot: python CUDD_tutorial/plot/lesson13_scalability.py

#include <iostream>
#include <fstream>
#include <chrono>
#include <string>

#include "cuddObj.hh"

using namespace std;
using namespace chrono;


// ============================================================
// ALU verification for a given N
// ============================================================

void run_ALU(int N, ofstream& csv)
{
    cout << "\n==========================================" << endl;
    cout << "Running ALU for N = " << N << endl;
    cout << "==========================================" << endl;


    // ========================================================
    // Create CUDD manager
    // ========================================================

    Cudd mgr(0, 0);


    // ========================================================
    // Start total runtime measurement
    // ========================================================

    auto start = high_resolution_clock::now();


    // ========================================================
    // INPUT VARIABLES
    // ========================================================

    BDD A[N];
    BDD B[N];

    for (int i = 0; i < N; i++)
    {
        A[i] = mgr.bddVar();
        B[i] = mgr.bddVar();
    }


    // Control variables

    BDD OP0 = mgr.bddVar();
    BDD OP1 = mgr.bddVar();


    // ========================================================
    // IMPLEMENTATION
    // ========================================================


    // --------------------------------------------------------
    // ADD
    // --------------------------------------------------------

    BDD add[N];

    BDD carry = mgr.bddZero();

    for (int i = 0; i < N; i++)
    {
        add[i] =
            A[i] ^ B[i] ^ carry;

        carry =
              (A[i] * B[i])
            + (A[i] * carry)
            + (B[i] * carry);
    }


    // --------------------------------------------------------
    // SUB
    // --------------------------------------------------------

    BDD sub[N];

    BDD borrow = mgr.bddOne();

    for (int i = 0; i < N; i++)
    {
        BDD Bn = !B[i];

        sub[i] =
            A[i] ^ Bn ^ borrow;

        borrow =
              (A[i] * Bn)
            + (A[i] * borrow)
            + (Bn * borrow);
    }


    // --------------------------------------------------------
    // AND
    // --------------------------------------------------------

    BDD and_result[N];

    for (int i = 0; i < N; i++)
    {
        and_result[i] =
            A[i] * B[i];
    }


    // --------------------------------------------------------
    // XOR
    // --------------------------------------------------------

    BDD xor_result[N];

    for (int i = 0; i < N; i++)
    {
        xor_result[i] =
            A[i] ^ B[i];
    }


    // ========================================================
    // ALU OUTPUT MUX
    // ========================================================

    BDD Y[N];

    for (int i = 0; i < N; i++)
    {
        BDD arithmetic =
            OP0.Ite(sub[i], add[i]);

        BDD logic =
            OP0.Ite(xor_result[i], and_result[i]);

        Y[i] =
            OP1.Ite(logic, arithmetic);
    }


    // ========================================================
    // SPECIFICATION
    // ========================================================

    BDD spec_add[N];
    BDD spec_sub[N];
    BDD spec_and[N];
    BDD spec_xor[N];


    // --------------------------------------------------------
    // Specification ADD
    // --------------------------------------------------------

    BDD spec_carry =
        mgr.bddZero();

    for (int i = 0; i < N; i++)
    {
        spec_add[i] =
            A[i] ^ B[i] ^ spec_carry;

        spec_carry =
              (A[i] * B[i])
            + spec_carry * (A[i] ^ B[i]);
    }


    // --------------------------------------------------------
    // Specification SUB
    // --------------------------------------------------------

    BDD spec_borrow =
        mgr.bddZero();

    for (int i = 0; i < N; i++)
    {
        spec_sub[i] =
            A[i] ^ B[i] ^ spec_borrow;

        spec_borrow =
              ((!A[i]) * B[i])
            + ((!(A[i] ^ B[i])) * spec_borrow);
    }


    // --------------------------------------------------------
    // Specification AND
    // --------------------------------------------------------

    for (int i = 0; i < N; i++)
    {
        spec_and[i] =
            A[i] * B[i];
    }


    // --------------------------------------------------------
    // Specification XOR
    // --------------------------------------------------------

    for (int i = 0; i < N; i++)
    {
        spec_xor[i] =
            A[i] ^ B[i];
    }


    // ========================================================
    // SPECIFICATION MUX
    // ========================================================

    BDD spec[N];

    for (int i = 0; i < N; i++)
    {
        BDD arithmetic =
            OP0.Ite(spec_sub[i], spec_add[i]);

        BDD logic =
            OP0.Ite(spec_xor[i], spec_and[i]);

        spec[i] =
            OP1.Ite(logic, arithmetic);
    }


    // ========================================================
    // FORMAL VERIFICATION
    // ========================================================

    bool pass = true;

    for (int i = 0; i < N; i++)
    {
        BDD diff =
            Y[i] ^ spec[i];

        if (!diff.IsZero())
        {
            pass = false;
            break;
        }
    }


    // ========================================================
    // Stop total runtime measurement
    // ========================================================

    auto end = high_resolution_clock::now();

    double runtime =
        duration<double>(end - start).count();


    // ========================================================
    // CUDD statistics
    // ========================================================

    unsigned long long live_nodes =
        mgr.ReadNodeCount();

    unsigned long long peak_nodes =
        mgr.ReadPeakNodeCount();


    // Number of input/control variables

    int variables =
        2 * N + 2;


    // ========================================================
    // Print result
    // ========================================================

    cout << "Variables      = "
         << variables << endl;

    cout << "Runtime        = "
         << runtime << " s" << endl;

    cout << "Live Nodes     = "
         << live_nodes << endl;

    cout << "Peak Nodes = "
         << peak_nodes << endl;

    cout << "Verification   = "
         << (pass ? "PASS" : "FAIL")
         << endl;


    // ========================================================
    // Write summary to CSV
    // ========================================================

    csv << N << ","
        << variables << ","
        << runtime << ","
        << live_nodes << ","
        << peak_nodes << ","
        << (pass ? "PASS" : "FAIL")
        << "\n";

    csv.flush();
}


// ============================================================
// MAIN
// ============================================================

int main()
{
    cout << "==========================================" << endl;
    cout << "CUDD ALU SCALABILITY EXPERIMENT" << endl;
    cout << "==========================================" << endl;


    // ========================================================
    // Open CSV file
    // ========================================================

    ofstream csv(
        "./CUDD_tutorial/result/alu_scalability.csv"
    );


    // CSV header

    csv << "N,Variables,Runtime,LiveNodes,PeakNodes,Result\n";


    // ========================================================
    // Run experiments
    // ========================================================

    int sizes[] =
    {
        4,
        8,
        16,
        32,
        64,
        128,
        256,
        512,
        1024
    };


    int num_sizes =
        sizeof(sizes) / sizeof(sizes[0]);


    for (int i = 0; i < num_sizes; i++)
    {
        run_ALU(
            sizes[i],
            csv
        );
    }


    // ========================================================
    // Close CSV
    // ========================================================

    csv.close();


    cout << "\n==========================================" << endl;
    cout << "SCALABILITY EXPERIMENT COMPLETE" << endl;
    cout << "==========================================" << endl;


    return 0;
}