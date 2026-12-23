#include <iostream>
#include "vectorforge/kmeans.h"
using namespace std;

int main() {
    vector<float> c = meanVector({{1, 2}, {2, 3}, {3, 4}});
    cout << c[0] << " " << c[1] << "\n";
}