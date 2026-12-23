#pragma once
#include <vector>
#include <algorithm>
#include <utility>
#include "vectorforge/metrics.h"

class VectorStore {
    std::vector<int> ids;
    std::vector<std::vector<float>> data;

public:
    void add(int id, const std::vector<float>& v) {
        ids.push_back(id);
        data.push_back(v);
    }

    int size() const {
        return ids.size();
    }

    std::vector<std::pair<float, int>> search(const std::vector<float>& query, size_t k) const {
        std::vector<std::pair<float, int>> scores;  // {score, id}

        for (size_t i = 0; i < data.size(); i++) {
            float score = cosineSimilarity(query,data[i]);
            scores.push_back({score, ids[i]});
        }

        std::sort(scores.rbegin(), scores.rend());  // bada score pehle
        if (k < scores.size()) scores.resize(k);    // sirf top k rakho
        return scores;
    }
};