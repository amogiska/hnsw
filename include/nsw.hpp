#pragma once

#include "hnsw_core.hpp"
#include <vector>
#include <queue>
#include <random>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <unordered_set>
#include <iostream>
#include <utility>

using namespace std;

class NSW{
public:
    using DistancePair = pair<float, uint32_t>;

    int M;

    NodeStorage storage;
    uint32_t entry_point;
    bool has_entry_point;

    NSW(int M = 16);

    vector<DistancePair> search(const vector<float>& query, size_t k, [[maybe_unused]] size_t ef = 100) const;

    void insert(const vector<float>& vector);
};

