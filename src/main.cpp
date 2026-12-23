#include <iostream>
#include "vectorforge/metrics.h"
using namespace std;

int main() {
    vector<float> a = {1, 2, 3}, b = {4, 5, 6};
    cout << "Dot: " << dotProduct(a, b) << "\n";
    cout << "Euclidean: " << euclideanDistance(a, b) << "\n";
    cout << "Cosine: " << cosineSimilarity(a, b) << "\n";
}