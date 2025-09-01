#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include "json.hpp"  // Include the nlohmann json header

using json = nlohmann::json;
using namespace std;

// Convert string in base 'base' to decimal integer
int baseToDecimal(const string& value, int base) {
    int result = 0;
    for (char c : value) {
        int digit = 0;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'A' && c <= 'F') digit = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f') digit = 10 + (c - 'a');
        else {
            cerr << "Invalid digit '" << c << "' in value\n";
            exit(1);
        }

        if (digit >= base) {
            cerr << "Digit " << digit << " not valid for base " << base << "\n";
            exit(1);
        }
        result = result * base + digit;
    }
    return result;
}

// Multiply two polynomials represented as vectors of coefficients
// coeffs stored from highest degree to constant term
vector<int> multiplyPoly(const vector<int>& p1, const vector<int>& p2) {
    int deg1 = p1.size() - 1;
    int deg2 = p2.size() - 1;
    vector<int> result(deg1 + deg2 + 1, 0);

    for (int i = 0; i <= deg1; ++i) {
        for (int j = 0; j <= deg2; ++j) {
            result[i + j] += p1[i] * p2[j];
        }
    }
    return result;
}

int main() {
    // Read JSON from input.json
    ifstream file("input2.json");
    if (!file) {
        cerr << "Cannot open input.json\n";
        return 1;
    }

    json data;
    file >> data;

    int n = data["keys"]["n"];
    int k = data["keys"]["k"];

    vector<int> roots;

    // Iterate over keys except "keys"
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (it.key() == "keys") continue;

        string baseStr = it.value()["base"];
        string valStr = it.value()["value"];
        int base = stoi(baseStr);

        int decimalValue = baseToDecimal(valStr, base);
        roots.push_back(decimalValue);
    }

    // Use first k roots
    if ((int)roots.size() < k) {
        cerr << "Not enough roots to solve polynomial\n";
        return 1;
    }
    roots.resize(k);

    // Polynomial starts at 1 (constant), represented as coeff vector:
    // highest degree to constant term: [1]
    vector<int> poly = {1};

    // Multiply poly by (x - r) = [1, -r]
    for (int r : roots) {
        vector<int> factor = {1, -r};
        poly = multiplyPoly(poly, factor);
    }

    // Print polynomial coefficients
    cout << "Polynomial coefficients (highest degree to constant except constant term):\n";

    // Print all coefficients except the constant term
    for (size_t i = 0; i < poly.size() - 1; ++i) {
        cout << poly[i];
        if (i < poly.size() - 2) cout << ", ";
    }
    cout << endl;

    // Print constant term separately
    cout << "Constant term:\n" << poly.back() << endl;

    return 0;
}
