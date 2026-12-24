# VectorForge

Vector search engine built from scratch in C++.

## Features

- Similarity metrics: dot product, Euclidean distance, cosine similarity
- Brute-force top-K search
- K-means clustering
- IVF index (approximate search) with `nprobe`

## How it works

1. K-means divides the vectors into groups, each with a centroid.
2. For a query, IVF picks the `nprobe` nearest centroids (Euclidean distance).
3. Only the vectors in those groups are compared (cosine similarity).

## Build and run

Requires g++ (C++17), CMake and Ninja.

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
.\build\vectorforge.exe
```

## Benchmark

10,000 vectors, 16 dimensions, random data, 100 groups, 100 queries, top 10, Release build.

| Search      | Recall | Time per query |
|-------------|--------|----------------|
| Brute-force | 100%   | 0.839 ms       |
| nprobe 1    | 28.1%  | 0.012 ms       |
| nprobe 5    | 66.0%  | 0.035 ms       |
| nprobe 10   | 83.4%  | 0.118 ms       |
| nprobe 20   | 95.5%  | 0.178 ms       |