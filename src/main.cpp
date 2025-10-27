#include "../include/nsw.hpp"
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

using namespace std;

int main() {
    NSW nsw(16);
    nsw.insert({1.0, 2.0, 3.0});
    nsw.insert({4.0, 5.0, 6.0});
    nsw.insert({7.0, 8.0, 9.0});
    nsw.insert({10.0, 11.0, 12.0});
    nsw.insert({13.0, 14.0, 15.0});
    nsw.insert({16.0, 17.0, 18.0});
    nsw.insert({19.0, 20.0, 21.0});

    cout << "Built NSW index with " << nsw.storage.size() << " nodes" << endl;

    vector<float> query = {1.0, 2.0, 3.0};
    vector<NSW::DistancePair> results = nsw.search(query, 3);
    cout << "Search results: " << endl;
    for(const auto& [distance, node_id] : results) {
        cout << "Distance: " << distance << ", Node ID: " << node_id << endl;
    }
    return 0;
}

