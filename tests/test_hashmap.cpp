#include <iostream>
#include <string>
#include "hashmap.h"

using namespace std;

int main() {
    HashMap myMap(4);

    for (int i = 1; i <= 100; i++) {
        myMap.put("key" + to_string(i), "value" + to_string(i));
    }

    cout << "Total elements: " << myMap.size() << endl;
    cout << "Total buckets: " << myMap.bucket_count() << endl;

    string result;
    int successful = 0;

    for (int i = 1; i <= 100; i++) {
        if (myMap.get("key" + to_string(i), result)) {
            successful++;
        }
    }

    cout << "Successfully retrieved: " << successful << endl;

    return 0;
}
