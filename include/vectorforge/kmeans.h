#pragma once
#include <vector>
#include "vectorforge/metrics.h"

int nearestCentroid(const std::vector<float>& v, const std::vector<std::vector<float>>& centroids) {
    int best = 0;
    float bestDist = euclideanDistance(v, centroids[0]);

    for (size_t i = 1; i < centroids.size(); i++) {
        float dist = euclideanDistance(v, centroids[i]);

        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}

std::vector<float> meanVector(const std::vector<std::vector<float>>& points) {
    std::vector<float> mean(points[0].size(), 0);  // shuru mein sab 0

    for (size_t i = 0; i < points.size(); i++) {
        for (size_t j = 0; j < mean.size(); j++) {
        mean[j] += points[i][j];
        }
    }

    for (size_t j = 0; j < mean.size(); j++) {
        mean[j] = mean[j] / points.size();
    }
    return mean;
}