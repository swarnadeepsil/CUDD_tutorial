// ALU implementation

/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson12.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson12.exe

To See the Result:
./CUDD_tutorial/result/lesson12.exe

*/

#include<iostream>
#include "cuddObj.hh"
using namespace std;

int main()
{
    Cudd mgr(0, 0);

    const int N = 4;

    BDD A[N];
    BDD B[N];

    // Convert to BDD variable or nodes
    for (int i = 0; i < N; i++)
    {
        A[i] = mgr.bddVar();
        B[i] = mgr.bddVar();
    }

    BDD OP0 = mgr.bddVar();
    BDD OP1 = mgr.bddVar();

    // ADD
    BDD add[N];
    BDD carry = mgr.bddZero();

    for(int i = 0; i < N; i++)
    {
        add[i] = A[i] ^ B[i] ^ carry;
        carry = (A[i] * B[i]) + (A[i] * carry) + (B[i] * carry);
    }

    //SUB
    BDD sub[N];
    BDD borrow = mgr.bddOne();

    for (int i =0; i < N; i++)
    {
        BDD Bn =  !B[i];
        
        sub[i] = A[i] ^ Bn ^ borrow;
        borrow = (A[i] * Bn) + (A[i] * borrow) + (Bn * borrow);
    }

    // AND
    BDD and_result[N];
    
    for(int i =0; i < N; i++)
    {
        and_result[i] = A[i] * B[i];
    }

    // XOR
    BDD xor_result[N];

    for(int i = 0; i < N; i++)
    {
        xor_result[i] = A[i] ^ B[i];
    }

    // ALU MUX
    BDD Y[N];

    for (int i= 0; i < N; i++)
    {
        BDD arithmetic = OP0.Ite(sub[i], add[i]);
        BDD logic = OP0.Ite(xor_result[i], and_result[i]);

        Y[i] = OP1.Ite(logic, arithmetic);
    }

    cout << "ALU constructed." << endl;

    // Specification
    BDD spec_add[N];
    BDD spec_sub[N];
    BDD spec_and[N];
    BDD spec_xor[N];

    // ADD spec
    BDD spec_carry =  mgr.bddZero();
    for(int i = 0; i< N; i++)
    {
        spec_add[i] = A[i] ^ B[i] ^ spec_carry;
        spec_carry = (A[i] * B[i]) + spec_carry * (A[i] ^ B[i]);
    }

    //SUB spec
    BDD spec_borrow = mgr.bddZero();
    for(int i = 0; i<N; i++)
    {
        spec_sub[i] = A[i] ^ B[i] ^ spec_borrow;
        spec_borrow = ((!A[i]) * B[i]) + ((!(A[i] ^ B[i])) * spec_borrow);
    }

    // AND spec
    
    for(int i =0; i < N; i++)
    {
        spec_and[i] = A[i] * B[i];
    }

    // XOR spec

    for(int i = 0; i < N; i++)
    {
        spec_xor[i] = A[i] ^ B[i]; // A[i] + B[i]; // delebarately giving wrong spec
    }

    // MUX spec
    BDD spec[N];
    
    for(int i =0; i<N; i++)
    {
        // OP0:
            // 0 -> ADD
            // 1 -> SUB
        BDD arithmetic = OP0.Ite(spec_sub[i], spec_add[i]);
        // OP0:
            // 0 -> AND
            // 1 -> XOR
        BDD logic = OP0.Ite(spec_xor[i], spec_and[i]);
        // OP1:
            // 0 -> arithmetic
            // 1 -> logic
        spec[i] = OP1.Ite(logic, arithmetic);
    }

// =========================================
// FORMAL VERIFICATION
// =========================================
    cout << "\n=========================================" << endl;
    cout << "ALU FORMAL VERIFICATION" << endl;
    cout << "=========================================" << endl;

    bool pass = true;

    for(int i = 0; i< N; i++){
        BDD diff = Y[i] ^ spec[i];

        cout << "Y" << i << ": ";
        if(diff.IsZero())
        {
            cout << "PASS" << endl;
        }
        else
        {
            cout << "FAIL" << endl;
            pass = false;
        }
    }
    // =========================================
    // FINAL RESULT
    // =========================================

    cout << "\n=========================================" << endl;

    if (pass)
    {
        cout << "ALU VERIFICATION PASSED" << endl;
    }
    else
    {
        cout << "ALU VERIFICATION FAILED" << endl;
    }

    cout << "=========================================" << endl;


    return 0;
}