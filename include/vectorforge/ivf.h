#pragma once
#include <vector>
#include <utility>
#include <algorithm>
#include "vectorforge/vector_store.h"
#include "vectorforge/kmeans.h"

class IVFIndex {
    std::vector<std::vector<float>> centroids;
    std::vector<VectorStore> lists;  // har centroid ka apna store

public:
    void train(const std::vector<std::vector<float>>& points, int k) {
        centroids = kmeans(points, k, 10);
        lists.assign(k, VectorStore());
    }

    void add(int id, const std::vector<float>& v) {
        int c = nearestCentroid(v, centroids);
        lists[c].add(id, v);
    }

    std::vector<std::pair<float, int>> search(const std::vector<float>& query, size_t topK, size_t nprobe) const {
        // step 1: har centroid ki distance nikalo
        std::vector<std::pair<float, int>> order;  // {distance, group number}
        for (size_t c = 0; c < centroids.size(); c++) {
            float d = euclideanDistance(query, centroids[c]);
            order.push_back({d, c});
        }
        std::sort(order.begin(), order.end());  // paas wala pehle

        // step 2: paas wale nprobe groups mein dhoondo
        std::vector<std::pair<float, int>> results;
        for (size_t p = 0; p < nprobe && p < order.size(); p++) {
            int c = order[p].second;
            auto part = lists[c].search(query, topK);
            results.insert(results.end(), part.begin(), part.end());
        }

        // step 3: sabse achhe topK rakho
        std::sort(results.rbegin(), results.rend());
        if (topK < results.size()) results.resize(topK);
        return results;
    }
};