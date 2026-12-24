#include <iostream>
#include "vectorforge/ivf.h"
using namespace std;

void show(const IVFIndex& index) {
    for (auto r : index.search({1, 8}, 4, 2)) cout << r.second << " ";
    cout << "\n";
}

int main() {
    vector<vector<float>> points = {{1, 9}, {9, 1}, {2, 8}, {8, 2}};

    IVFIndex index;
    index.train(points, 2);
    for (int i = 0; i < 4; i++) index.add(i + 1, points[i]);

    cout << "before: ";
    show(index);

    if (!index.save("data/index.txt")) {
        cout << "Save failed\n";
        return 1;
    }

    IVFIndex loaded;
    if (!loaded.load("data/index.txt")) {
        cout << "Load failed\n";
        return 1;
    }

    cout << "after:  ";
    show(loaded);
}