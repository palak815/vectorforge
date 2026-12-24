# VectorForge

Vector search engine built from scratch in C++.

## Features

- Similarity metrics: dot product, Euclidean distance, cosine similarity
- Brute-force top-K search
- K-means clustering
- IVF index (approximate search) with `nprobe`
- Save and load index
- Command line interface
- Document search app

## How it works

1. K-means divides the vectors into groups, each with a centroid.
2. For a query, IVF picks the `nprobe` nearest centroids (Euclidean distance).
3. Only the vectors in those groups are compared (cosine similarity).

## Build

Requires g++ (C++17), CMake and Ninja.

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Usage

Build an index (file, number of groups), then search (topK, nprobe, query):

```
.\build\vectorforge.exe build scripts/sample.txt 2
.\build\vectorforge.exe search 2 1 1 8
```

Document search:

```
.\build\docsearch.exe cricket match
```

Tests, benchmark and plots:

```
.\build\tests.exe
.\build\benchmark.exe
.\build\plot.exe
```

## Benchmark: 128 dimensions

Synthetic clustered data (100 centers), 100 queries, top 10, Release build. Groups = square root of the number of vectors.

| Vectors | Brute-force | IVF, nprobe 5 | Recall | Speedup |
|---------|-------------|---------------|--------|---------|
| 1,000   | 0.236 ms    | 0.090 ms      | 96.5%  | 2.6x    |
| 10,000  | 2.596 ms    | 0.274 ms      | 100%   | 9.5x    |
| 100,000 | 27.092 ms   | 0.536 ms      | 99.9%  | 50x     |

![Recall vs nprobe](benchmarks/recall.svg)

![Time per query](benchmarks/speed.svg)

## Benchmark: 16 dimensions

10,000 vectors, uniform random data, 100 groups, top 10.

| Search      | Recall | Time per query |
|-------------|--------|----------------|
| Brute-force | 100%   | 0.839 ms       |
| nprobe 1    | 28.1%  | 0.012 ms       |
| nprobe 5    | 66.0%  | 0.035 ms       |
| nprobe 10   | 83.4%  | 0.118 ms       |
| nprobe 20   | 95.5%  | 0.178 ms       |

Random data has no natural groups, so recall is much lower here.

## Limitations

- Document search matches exact words only.
- K-means uses Euclidean distance while search uses cosine similarity.