
#include <iostream>
#include <string>
#include "KeyValuePair.h"
#include "SplayTree.h"

using namespace std;

class TreeMap {
private:
    SplayTree<KeyValuePair> tree;

public:
    void insert(string key, string value) {
        KeyValuePair pair(key, value);
        tree.insert(pair);
    }

    string get(string key) {
        KeyValuePair searchPair(key, "");
        KeyValuePair* result = tree.find(searchPair);

        if (result != nullptr) {
            return result->getValue();
        }

        return "";
    }

    bool remove(string key) {
        KeyValuePair searchPair(key, "");
        return tree.remove(searchPair);
    }
};

int main() {
    TreeMap map;

    map.insert("name", "Aryan");
    map.insert("college", "Harper");
    map.insert("major", "Computer Science");
    map.insert("country", "USA");

    cout << "Name: " << map.get("name") << endl;
    cout << "College: " << map.get("college") << endl;
    cout << "Major: " << map.get("major") << endl;
    cout << "Country: " << map.get("country") << endl;

    cout << "Missing key: " << map.get("age") << endl;

    if (map.remove("college")) {
        cout << "College was deleted." << endl;
    }
    else {
        cout << "College was not found." << endl;
    }

    cout << "College after deletion: "
         << map.get("college") << endl;

    map.insert("college", "UIUC");

    cout << "Updated college: "
         << map.get("college") << endl;

    return 0;
}
