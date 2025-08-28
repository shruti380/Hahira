#include <bits/stdc++.h>
#include <fstream>
#include "json.hpp"   // nlohmann/json.hpp (header only)

using namespace std;
using json = nlohmann::json;

// Convert base-N string to decimal
long long baseToDecimal(const string &num, int base) {
    long long result = 0;
    for (char c : num) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = 10 + (tolower(c) - 'a');
        result = result * base + digit;
    }
    return result;
}

// Function to evaluate polynomial constant term using Lagrange Interpolation
double findConstantTerm(vector<pair<int,long long>> &points, int k) {
    // We need first k points (degree = k-1)
    double c = 0.0;
    for (int i = 0; i < k; i++) {
        double term = points[i].second;
        int xi = points[i].first;

        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            int xj = points[j].first;
            term *= (0 - xj) / (double)(xi - xj);  // Evaluate at x=0
        }
        c += term;
    }
    return c;
}

int main() {
    // Open JSON file
    ifstream file("input1.json"); // 🔹 Change to input2.json for second test
    if (!file.is_open()) {
        cerr << "Error: Could not open input.json file!" << endl;
        return 1;
    }

    json j;
    file >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];
    cout << "n = " << n << ", k = " << k << "\n\n";

    // Store (x,y) points
    vector<pair<int,long long>> points;
    for (auto& [key, val] : j.items()) {
        if (key == "keys") continue;
        int x = stoi(key);
        int base = stoi(val["base"].get<string>());
        string encodedValue = val["value"];
        long long y = baseToDecimal(encodedValue, base);
        points.push_back({x, y});
        cout << "x = " << x << ", y = " << y << "\n";
    }

    // Sort by x just in case
    sort(points.begin(), points.end());

    // Find constant term
    double c = findConstantTerm(points, k);
    cout << "\nConstant term (c) = " << round(c) << endl;

    return 0;
}
