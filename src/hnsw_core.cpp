#include "include/hnsw_core.hpp"
#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <chrono>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <atomic>
#include <memory>

using namespace std;


float l2_distance(const vector<float>& vec1, const vector<float>& vec2){
    if(vec1.size() != vec2.size()) {
        throw invalid_argument("Vectors have different dimensions");
    }
    float dist = 0;
    for(size_t i = 0; i < vec1.size(); i++) {
        dist += (vec1[i] - vec2[i]) * (vec1[i] - vec2[i]);
    }
    return sqrt(dist);
}

