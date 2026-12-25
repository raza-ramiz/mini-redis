#include "hashmap.h"

HashMap::HashMap(size_t bucket_count) {
    buckets_.resize(bucket_count, nullptr);
    count_ = 0;
}

size_t HashMap::index_for(const string& key) const {
    size_t hash = 14695981039346656037ULL;

    for (char c : key) {
        hash ^= static_cast<unsigned char>(c);
        hash *= 1099511628211ULL;
    }

    return hash % buckets_.size();
}
void HashMap::put(const string& key, const string& value) {

    size_t index = index_for(key);

    Node* current = buckets_[index];

    while (current != nullptr) {

        if (current->key == key) {
            current->value = value;
            return;
        }

        current = current->next;
    }

    Node* newNode = new Node{key, value, buckets_[index]};

    buckets_[index] = newNode;

    count_++;
	double loadFactor = static_cast<double>(count_) / buckets_.size();

if (loadFactor > 0.75) {
    resize();
}
}
bool HashMap::remove(const string& key) {

    size_t index = index_for(key);

    Node* current = buckets_[index];
    Node* previous = nullptr;

    while (current != nullptr) {

        if (current->key == key) {

            if (previous == nullptr) {
                buckets_[index] = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;
            count_--;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}
HashMap::~HashMap() {

    for (size_t i = 0; i < buckets_.size(); i++) {

        Node* current = buckets_[i];

        while (current != nullptr) {

            Node* temp = current;

            current = current->next;

            delete temp;
        }
    }
}
size_t HashMap::size() const {
    return count_;
}
bool HashMap::get(const string& key, string& value) const {

    size_t index = index_for(key);

    Node* current = buckets_[index];

    while (current != nullptr) {

        if (current->key == key) {
            value = current->value;
            return true;
        }

        current = current->next;
    }

    return false;
}
void HashMap::resize() {
    vector<Node*> old_buckets;
    old_buckets.swap(buckets_);

    buckets_.resize(old_buckets.size() * 2, nullptr);

    for (size_t i = 0; i < old_buckets.size(); i++) {
        Node* current = old_buckets[i];

        while (current != nullptr) {
            Node* nextNode = current->next;

            size_t newIndex = index_for(current->key);

            current->next = buckets_[newIndex];
            buckets_[newIndex] = current;

            current = nextNode;
        }
    }
}
size_t HashMap::bucket_count() const {
    return buckets_.size();
}
