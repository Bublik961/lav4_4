#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cstdlib>

using namespace std;

bool isEqual(double a, double b) {
    return fabs(a - b) < 0.001;
}

bool runTest(double a, int n, double expR3, double expR5, double expR8, double expR10, double expRn) {
    ofstream inFile("input.txt");
    inFile << a << " " << n << "\n";
    inFile.close();

    system("./solution < input.txt > output.txt");

    ifstream outFile("output.txt");
    if (!outFile.is_open()) {
        cout << "Error: cannot open output.txt\n";
        return false;
    }

    string word;
    double r3 = 0, r5 = 0, r8 = 0, r10 = 0, rn = 0;

 
    while (outFile >> word) {
        if (word == "Triangle") { 
            outFile >> word; 
            outFile >> r3; 
        }
        if (word == "Pentagon") { 
            outFile >> word; 
            outFile >> r5; 
        }
        if (word == "Octagon") { 
            outFile >> word; 
            outFile >> r8; 
        }
        if (word == "Decagon") { 
            outFile >> word; 
            outFile >> r10; 
        }
        if (word == "check:") { 
            outFile >> rn; 
        }
    }
    outFile.close();

    if (!isEqual(r3, expR3) || !isEqual(r5, expR5) ||!isEqual(r8, expR8) || !isEqual(r10, expR10) || !isEqual(rn, expRn)) {
        cout << "Сalculation error" << endl;
        cout << "Received:  " << r3 << " " << r5 << " " << r8 << " " << r10 << " " << rn << "\n";
        cout << "Expected: " << expR3 << " " << expR5 << " " << expR8 << " " << expR10 << " " << expRn << "\n";
        return false;
    }

    return true;
}

int main() {
    cout << "Running test 1 (a = 10, n = 3)\n";
    if (!runTest(10.0, 3, 5.7735, 8.5065, 13.0656, 16.1803, 5.7735)) {
        return 1; 
    }

    cout << "Test 1 passed\n";

    cout << "Running test 2 (a = 6, n = 8)\n";
    if (!runTest(6.0, 8, 3.4641, 5.1039, 7.8394, 9.7082, 7.8394)) {
        return 1; 
    }
    cout << "Test 2 passed\n";

    cout << "\nAll tests passed";
    return 0; 
}