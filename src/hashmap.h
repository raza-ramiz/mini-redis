#ifndef HASHMAP_H
#define HASHMAP_H

#include <string>
#include <vector>
#include <cstddef>

using namespace std;

class HashMap {
private:
    struct Node {
        string key;
        string value;
        Node* next;
    };

    vector<Node*> buckets_;
    size_t count_;

    size_t index_for(const string& key) const;
    void resize();

public:
    explicit HashMap(size_t bucket_count = 8);

    ~HashMap();

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    void put(const string& key, const string& value);
    bool get(const string& key, string& value) const;
    bool remove(const string& key);

    size_t size() const;
    size_t bucket_count() const;
};

#endif

