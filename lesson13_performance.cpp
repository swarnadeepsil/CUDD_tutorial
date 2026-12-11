// ALU implementation and performance

/*
To Run this Code:
g++ -std=c++17 -g \
-I/ucrt64/include \
-I/c/msys64/home/User/cudd/cplusplus \
./CUDD_tutorial/lesson13_performance.cpp \
/c/msys64/home/User/cudd/cplusplus/.libs/libobj.a \
/ucrt64/lib/libcudd.a \
-o ./CUDD_tutorial/result/lesson13_performance.exe

To See the Result:
./CUDD_tutorial/result/lesson13_performance.exe

To Plot:
python CUDD_tutorial/plot/lesson13_performance.py

*/

#include<iostream> // cout
#include<fstream> //CSV file
#include<chrono> // runtime measurement
#include<string> // step names
#include "cuddObj.hh"

using namespace std;
using namespace chrono;

// Benchmark Helper
struct Benchmark
{
    Cudd& mgr; // This stores a reference to your CUDD manager

    high_resolution_clock :: time_point start; // This stores a timestamp

    ofstream csv; // write output data to csv 

    Benchmark(Cudd& manager, const string& filename) : mgr(manager)  // Constructor : it execute autometically when calling the object
    {
        start = high_resolution_clock :: now(); 

        csv.open(filename); // oprn the .csv file

        csv << "Step,Time,LiveNodes,PeakNodes\n"; // csv header
    }

    double elapsed()  // measure and return time interval
    {
        auto now = high_resolution_clock :: now();
        
        return duration<double>(now - start).count(); // duration<double> : convert duration to second
                                                    // .count() : extract numerical value
    }
    
    void record(const string& step)
    {
        double time = elapsed();

        unsigned long long live_nodes = mgr.ReadNodeCount(); // current node count
        unsigned long long peak_nodes =mgr.ReadPeakNodeCount();

        cout << step
            << " | Time = " << time
            << " s"
            << " | Live Nodes = " << live_nodes
            << " | Peak Nodes = " << peak_nodes << endl;
        
        csv << step << "," << time << "," << live_nodes << "," << peak_nodes << "\n"; // Write benchmark data to CSV
        csv.flush(); // Immediately push the buffered data into the file
    }

    ~Benchmark() // destructor : It runs automatically when the object is destroyed.
    {
        csv.close(); // close the csv file
    }
};



int main()
{
    const int N = 256;

    Cudd mgr(0, 0);

    Benchmark bench (mgr, "./CUDD_tutorial/result/alu_performance.csv");

    BDD A[N];
    BDD B[N];

    // Convert to BDD variable or nodes
    for (int i = 0; i < N; i++)
    {
        A[i] = mgr.bddVar();
        bench.record("Create_A" + to_string(i));

        B[i] = mgr.bddVar();
        bench.record("Create_B" + to_string(i));
    }

    BDD OP0 = mgr.bddVar();
    BDD OP1 = mgr.bddVar();

    bench.record("Create_OP0");
    bench.record("Create_OP1");

    // ADD
    BDD add[N];
    BDD carry = mgr.bddZero();

    for(int i = 0; i < N; i++)
    {
        add[i] = A[i] ^ B[i] ^ carry;
        carry = (A[i] * B[i]) + (A[i] * carry) + (B[i] * carry);

        bench.record("ADD_bit_" + to_string(i));
    }
    bench.record("ADD_complete");

    //SUB
    BDD sub[N];
    BDD borrow = mgr.bddOne();

    for (int i =0; i < N; i++)
    {
        BDD Bn =  !B[i];
        
        sub[i] = A[i] ^ Bn ^ borrow;
        borrow = (A[i] * Bn) + (A[i] * borrow) + (Bn * borrow);
        bench.record("SUB_bit_" + to_string(i));
    }
    bench.record("SUB_complete");

    // AND
    BDD and_result[N];
    
    for(int i =0; i < N; i++)
    {
        and_result[i] = A[i] * B[i];
        bench.record("AND_bit_" + to_string(i));
    }
    bench.record("AND_complete");

    // XOR
    BDD xor_result[N];

    for(int i = 0; i < N; i++)
    {
        xor_result[i] = A[i] ^ B[i];
        bench.record("XOR_bit_" + to_string(i));
    }
    bench.record("XOR_complete");

    // ALU MUX
    BDD Y[N];

    for (int i= 0; i < N; i++)
    {
        BDD arithmetic = OP0.Ite(sub[i], add[i]);
        BDD logic = OP0.Ite(xor_result[i], and_result[i]);

        Y[i] = OP1.Ite(logic, arithmetic);
        bench.record("MUX_bit_" + to_string(i));
    }
    bench.record("MUX_complete");

    bench.record("Implementation_complete");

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
        bench.record("SPEC_ADD_bit_" + to_string(i));
    }

    //SUB spec
    BDD spec_borrow = mgr.bddZero();
    for(int i = 0; i<N; i++)
    {
        spec_sub[i] = A[i] ^ B[i] ^ spec_borrow;
        spec_borrow = ((!A[i]) * B[i]) + ((!(A[i] ^ B[i])) * spec_borrow);
        bench.record("SPEC_SUB_bit_" + to_string(i));
    }

    // AND spec
    
    for(int i =0; i < N; i++)
    {
        spec_and[i] = A[i] * B[i];
        bench.record("SPEC_AND_bit_" + to_string(i));
    }

    // XOR spec

    for(int i = 0; i < N; i++)
    {
        spec_xor[i] = A[i] ^ B[i]; // A[i] + B[i]; // delebarately giving wrong spec
        bench.record("SPEC_XOR_bit_" + to_string(i));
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
        bench.record("SPEC_MUX_bit_" + to_string(i));
    }
    bench.record("Specification_complete");

// =========================================
// FORMAL VERIFICATION
// =========================================
    cout << "\n=========================================" << endl;
    cout << "ALU FORMAL VERIFICATION" << endl;
    cout << "=========================================" << endl;

    bool pass = true;

    for(int i = 0; i< N; i++){
        BDD diff = Y[i] ^ spec[i];
        bench.record("VERIFY_bit_" + to_string(i));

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
    bench.record("Verification_complete");
    // =========================================
    // FINAL RESULT
    // =========================================

    cout << "\n=========================================" << endl;

    if (pass)
    {
        cout << "ALU VERIFICATION PASSED" << endl;
        bench.record("PASS");
    }
    else
    {
        cout << "ALU VERIFICATION FAILED" << endl;
        bench.record("FAIL");
    }

    cout << "=========================================" << endl;
    cout << endl;

    cout << "CUDD MANAGER STATISTICS" << endl;
    cout << "=========================================" << endl;

    mgr.info();

    return 0;
}