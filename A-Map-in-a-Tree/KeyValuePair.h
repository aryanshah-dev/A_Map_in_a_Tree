
#ifndef KEYVALUEPAIR_H
#define KEYVALUEPAIR_H

#include <string>
using namespace std;

class KeyValuePair {
private:
    string key;
    string value;

public:
    KeyValuePair(string k = "", string v = "") {
        key = k;
        value = v;
    }

    string getKey() const {
        return key;
    }

    string getValue() const {
        return value;
    }

    void setValue(string v) {
        value = v;
    }

    bool operator<(const KeyValuePair& other) const {
        return key < other.key;
    }

    bool operator>(const KeyValuePair& other) const {
        return key > other.key;
    }

    bool operator<=(const KeyValuePair& other) const {
        return key <= other.key;
    }

    bool operator>=(const KeyValuePair& other) const {
        return key >= other.key;
    }

    bool operator==(const KeyValuePair& other) const {
        return key == other.key;
    }
};

#endif
    