#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "vectorforge/ivf.h"
using namespace std;

const string INDEX_PATH = "data/index.txt";

int usage() {
    cout << "Usage:\n"
         << "  vectorforge build <file> <groups>\n"
         << "  vectorforge search <topK> <nprobe> <numbers...>\n";
    return 1;
}

int build(const string& path, int k) {
    ifstream in(path);
    size_t n, dim;
    if (!(in >> n >> dim) || dim == 0) {
        cout << "Cannot read file: " << path << "\n";
        return 1;
    }

    vector<int> ids(n);
    vector<vector<float>> points(n, vector<float>(dim));
    for (size_t i = 0; i < n; i++) {
        in >> ids[i];
        for (float& x : points[i]) in >> x;
    }
    if (!in || k < 1 || static_cast<size_t>(k) > n) {
        cout << "Bad data or group count\n";
        return 1;
    }

    IVFIndex index;
    index.train(points, k);
    for (size_t i = 0; i < n; i++) index.add(ids[i], points[i]);

    filesystem::create_directories("data");
    if (!index.save(INDEX_PATH)) {
        cout << "Save failed\n";
        return 1;
    }
    cout << "Indexed " << n << " vectors\n";
    return 0;
}

int search(int topK, int nprobe, const vector<float>& query) {
    IVFIndex index;
    if (!index.load(INDEX_PATH)) {
        cout << "No index found. Run build first.\n";
        return 1;
    }
    if (topK < 1 || nprobe < 1 || query.size() != index.dimension()) {
        cout << "Need topK >= 1, nprobe >= 1 and " << index.dimension() << " numbers\n";
        return 1;
    }
    for (auto r : index.search(query, topK, nprobe)) {
        cout << "ID: " << r.second << "  Score: " << r.first << "\n";
    }
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) return usage();
    string command = argv[1];

    try {
        if (command == "build" && argc == 4) {
            return build(argv[2], stoi(argv[3]));
        }
        if (command == "search" && argc >= 5) {
            vector<float> query;
            for (int i = 4; i < argc; i++) query.push_back(stof(argv[i]));
            return search(stoi(argv[2]), stoi(argv[3]), query);
        }
    } catch (const exception&) {
        cout << "Invalid number\n";
        return 1;
    }
    return usage();
}