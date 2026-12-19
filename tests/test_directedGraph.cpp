#include <iostream>
#include <stdexcept>
#include "../include/directedGraph.h"
using namespace std;

int main(){
    directedGraph dg;

    dg.addVertex();
    dg.addVertex();
    dg.addVertex();

    try{
        dg.addEdge(1,2);
        cout<<"Test 1 Passed: Edge 1 -> 2 Added\n";
    }
    catch(const exception& e){
        cout<<"Test 1 Failed: "<<e.what()<<endl;
    }

    cout << "1 -> 2 exists: " << dg.isNeighbour(1, 2) << '\n';
    cout << "2 -> 1 exists: " << dg.isNeighbour(2, 1) << "\n\n";

    // Test 3: Add reverse edge
    try {
        dg.addEdge(2, 1);
        cout << "Test 3 passed: Reverse edge 2 -> 1 added\n";
    }
    catch (const exception& e) {
        cout << "Test 3 failed: " << e.what() << '\n';
    }

    // Test 4: Duplicate edge
    try {
        dg.addEdge(1, 2);
        cout << "Test 4 failed: Duplicate accepted\n";
    }
    catch (const invalid_argument& e) {
        cout << "Test 4 passed: Duplicate rejected\n";
    }

    // Test 5: Self-loop
    try {
        dg.addEdge(2, 2);
        cout << "Test 5 failed: Self-loop accepted\n";
    }
    catch (const invalid_argument& e) {
        cout << "Test 5 passed: Self-loop rejected\n";
    }

    // Test 6: Invalid vertex
    try {
        dg.addEdge(1, 5);
        cout << "Test 6 failed: Invalid vertex accepted\n";
    }
    catch (const out_of_range& e) {
        cout << "Test 6 passed: Invalid vertex rejected\n";
    }

    return 0;
}