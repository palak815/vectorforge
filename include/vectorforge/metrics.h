#pragma once
#include <vector>
#include <cmath>

float dotProduct(const std::vector<float>& a, const std::vector<float>& b) {
    float sum = 0;
    for (int i = 0; i < a.size(); i++) {
        sum=sum+a[i]*b[i];
    }
    return sum;
}

float euclideanDistance(const std::vector<float>& a, const std::vector<float>& b) {
    float sum = 0;
    for (int i = 0; i < a.size(); i++) {
        float diff = a[i]-b[i]; // 0 hata ke: a[i] minus b[i]
        sum=sum+diff*diff;
    }
    return std::sqrt(sum);
}

float cosineSimilarity(const std::vector<float>& a, const std::vector<float>& b) {
    float lenA = std::sqrt(dotProduct(a, a));
    float lenB = std::sqrt(dotProduct(b,b));

    if (lenA == 0 || lenB == 0) return 0; // zero se divide nahi kar sakte

    return dotProduct(a,b)/(lenA*lenB);
}