#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <chrono>
#include "hashmap.h"

using namespace std;
using namespace chrono;

int main() {
    const int N = 100000;

    HashMap myMap(8);
    unordered_map<string, string> stlMap;

    vector<string> keys;
    vector<string> values;

    for (int i = 0; i < N; i++) {
        keys.push_back("key" + to_string(i));
        values.push_back("value" + to_string(i));
    }

    // Custom HashMap insertion
    auto start = high_resolution_clock::now();

    for (int i = 0; i < N; i++) {
        myMap.put(keys[i], values[i]);
    }

    auto stop = high_resolution_clock::now();

    auto customInsert = duration_cast<microseconds>(stop - start).count();

    // STL HashMap insertion
    start = high_resolution_clock::now();

    for (int i = 0; i < N; i++) {
        stlMap[keys[i]] = values[i];
    }

    stop = high_resolution_clock::now();

    auto stlInsert = duration_cast<microseconds>(stop - start).count();

    // Custom HashMap search
    string result;

    start = high_resolution_clock::now();

    for (int i = 0; i < N; i++) {
        myMap.get(keys[i], result);
    }

    stop = high_resolution_clock::now();

    auto customSearch = duration_cast<microseconds>(stop - start).count();

    // STL HashMap search
    start = high_resolution_clock::now();

    for (int i = 0; i < N; i++) {
        stlMap.find(keys[i]);
    }

    stop = high_resolution_clock::now();

    auto stlSearch = duration_cast<microseconds>(stop - start).count();

    cout << "\n----- BENCHMARK RESULTS -----\n";

    cout << "Elements: " << N << endl;

    cout << "\nInsertion Time:\n";
    cout << "Custom HashMap: " << customInsert << " microseconds\n";
    cout << "STL unordered_map: " << stlInsert << " microseconds\n";

    cout << "\nSearch Time:\n";
    cout << "Custom HashMap: " << customSearch << " microseconds\n";
    cout << "STL unordered_map: " << stlSearch << " microseconds\n";

    return 0;
}
