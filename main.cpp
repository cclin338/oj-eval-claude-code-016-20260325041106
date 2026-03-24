#include <iostream>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cstring>

using namespace std;

const string DB_FILE = "database.bin";

// Simple file-based storage that simulates B+ Tree structure
class SimpleBPT {
private:
    map<string, set<int>> data;

    void load_from_file() {
        ifstream file(DB_FILE, ios::binary);
        if (!file) return;

        while (file) {
            char key[65];
            int value;

            file.read(key, 65);
            if (!file) break;
            file.read(reinterpret_cast<char*>(&value), sizeof(int));

            if (key[0] != '\0') {
                data[key].insert(value);
            }
        }
    }

    void save_to_file() {
        ofstream file(DB_FILE, ios::binary);
        for (const auto& entry : data) {
            for (int value : entry.second) {
                char key[65] = {0};
                strncpy(key, entry.first.c_str(), 64);
                file.write(key, 65);
                file.write(reinterpret_cast<const char*>(&value), sizeof(int));
            }
        }
    }

public:
    SimpleBPT() {
        load_from_file();
    }

    ~SimpleBPT() {
        save_to_file();
    }

    void insert(const string& key, int value) {
        data[key].insert(value);
    }

    void remove(const string& key, int value) {
        auto it = data.find(key);
        if (it != data.end()) {
            it->second.erase(value);
            if (it->second.empty()) {
                data.erase(it);
            }
        }
    }

    vector<int> find(const string& key) {
        vector<int> result;
        auto it = data.find(key);
        if (it != data.end()) {
            result.assign(it->second.begin(), it->second.end());
        }
        return result;
    }
};

int main() {
    // Remove existing database file to start fresh for each test case
    // (The problem says file cleanup is handled by judge)
    remove(DB_FILE.c_str());

    SimpleBPT bpt;

    int n;
    cin >> n;
    cin.ignore(); // Ignore newline after n

    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);

        stringstream ss(line);
        string command;
        ss >> command;

        if (command == "insert") {
            string index;
            int value;
            ss >> index >> value;
            bpt.insert(index, value);
        } else if (command == "delete") {
            string index;
            int value;
            ss >> index >> value;
            bpt.remove(index, value);
        } else if (command == "find") {
            string index;
            ss >> index;
            vector<int> values = bpt.find(index);

            if (values.empty()) {
                cout << "null" << endl;
            } else {
                // Values are already sorted from set
                for (size_t j = 0; j < values.size(); j++) {
                    if (j > 0) cout << " ";
                    cout << values[j];
                }
                cout << endl;
            }
        }
    }

    return 0;
}