#pragma once
#include <vector>
#include <utility>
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
        int c =nearestCentroid(v,centroids);
        lists[c].add(id, v);
    }

    std::vector<std::pair<float, int>> search(const std::vector<float>& query, size_t topK) const {
        int c = nearestCentroid(query, centroids); 
        return lists[c].search(query, topK);
    }
};