#pragma once
#include <vector>
#include <algorithm>
#include <utility>
#include <iostream>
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
            float score = cosineSimilarity(query, data[i]);
            scores.push_back({score, ids[i]});
        }

        std::sort(scores.rbegin(), scores.rend());
        if (k < scores.size()) scores.resize(k);
        return scores;
    }

    void save(std::ostream& out) const {
        out << ids.size() << "\n";
        for (size_t i = 0; i < ids.size(); i++) {
            out << ids[i] << " " << data[i].size();
            for (float x : data[i]) out << " " << x;
            out << "\n";
        }
    }

    bool load(std::istream& in) {
        ids.clear();
        data.clear();
        size_t n;
        if (!(in >> n)) return false;
        for (size_t i = 0; i < n; i++) {
            int id;
            size_t dim;
            if (!(in >> id >> dim)) return false;
            std::vector<float> v(dim);
            for (float& x : v) in >> x;
            add(id, v);
        }
        return !in.fail();
    }
};