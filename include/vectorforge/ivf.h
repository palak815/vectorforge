#pragma once
#include <vector>
#include <utility>
#include <algorithm>
#include <fstream>
#include <string>
#include "vectorforge/vector_store.h"
#include "vectorforge/kmeans.h"

class IVFIndex {
    std::vector<std::vector<float>> centroids;
    std::vector<VectorStore> lists;

public:
    size_t dimension() const { return centroids.empty() ? 0 : centroids[0].size(); }
    void train(const std::vector<std::vector<float>>& points, int k) {
        centroids = kmeans(points, k, 10);
        lists.assign(k, VectorStore());
    }

    void add(int id, const std::vector<float>& v) {
        int c = nearestCentroid(v, centroids);
        lists[c].add(id, v);
    }

    std::vector<std::pair<float, int>> search(const std::vector<float>& query, size_t topK, size_t nprobe) const {
        std::vector<std::pair<float, int>> order;
        for (size_t c = 0; c < centroids.size(); c++) {
            float d = euclideanDistance(query, centroids[c]);
            order.push_back({d, c});
        }
        std::sort(order.begin(), order.end());

        std::vector<std::pair<float, int>> results;
        for (size_t p = 0; p < nprobe && p < order.size(); p++) {
            int c = order[p].second;
            auto part = lists[c].search(query, topK);
            results.insert(results.end(), part.begin(), part.end());
        }

        std::sort(results.rbegin(), results.rend());
        if (topK < results.size()) results.resize(topK);
        return results;
    }

    bool save(const std::string& path) const {
        std::ofstream out(path);
        if (!out) return false;
        out.precision(9);  // float ki value poori save ho

        out << centroids.size() << "\n";
        for (const auto& c : centroids) {
            out << c.size();
            for (float x : c) out << " " << x;
            out << "\n";
        }
        for (const auto& list : lists) list.save(out);
        return out.good();
    }

    bool load(const std::string& path) {
        std::ifstream in(path);
        size_t k;
        if (!(in >> k)) return false;

        centroids.assign(k, {});
        lists.assign(k, VectorStore());
        for (auto& c : centroids) {
            size_t dim;
            if (!(in >> dim)) return false;
            c.resize(dim);
            for (float& x : c) in >> x;
        }
        for (auto& list : lists) {
            if (!list.load(in)) return false;
        }
        return true;
    }
};