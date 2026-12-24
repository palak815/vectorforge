#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>
#include "vectorforge/vector_store.h"
using namespace std;

const size_t DIM = 1024;
const set<string> COMMON = {"a", "an", "the", "is", "in", "it", "to", "and", "of", "for", "by"};

vector<float> toVector(const string& text) {
    vector<float> v(DIM, 0);
    string word;

    for (char ch : text + " ") {
        unsigned char c = ch;
        if (isalnum(c)) {
            word += static_cast<char>(tolower(c));
        } else if (!word.empty()) {
            if (!COMMON.count(word)) {
                v[hash<string>{}(word) % DIM] += 1;  // word ki ginti badhao
            }
            word.clear();
        }
    }
    return v;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: docsearch <words...>\n";
        return 1;
    }

    ifstream in("scripts/docs.txt");
    if (!in) {
        cout << "scripts/docs.txt not found\n";
        return 1;
    }

    VectorStore store;
    vector<string> docs;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        store.add(docs.size(), toVector(line));
        docs.push_back(line);
    }

    string query;
    for (int i = 1; i < argc; i++) query += string(argv[i]) + " ";

    bool found = false;
    for (auto r : store.search(toVector(query), 3)) {
        if (r.first <= 0) continue;  // koi word match nahi
        cout << r.first << "  " << docs[r.second] << "\n";
        found = true;
    }
    if (!found) cout << "No matching document\n";
}