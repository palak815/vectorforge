#include <iostream>
#include "vectorforge/vector_store.h"
using namespace std;

int main() {
    VectorStore store;
    store.add(1, {1, 2, 3});
    store.add(2, {4, 5, 6});
    store.add(3, {-1, -2, -3});

    for (auto result : store.search({1, 2, 3}, 2)) {
        cout << "ID: " << result.second << "  Score: " << result.first << "\n";
    }
}