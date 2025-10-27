#include "../include/nsw.hpp"
#include <queue>
#include <unordered_set>
#include <limits>
#include <iostream>
#include <algorithm>

using namespace std;

NSW::NSW(int M) : M(M), has_entry_point(false) {}

vector<NSW::DistancePair> NSW::search(const vector<float>& query, size_t k, [[maybe_unused]] size_t ef) const {
    // max heap to store the results
    priority_queue<DistancePair> results;

    // min heap to store the candidates
    priority_queue<DistancePair, vector<DistancePair>, greater<DistancePair>> candidates;

    unordered_set<uint32_t> visited;

    if(!has_entry_point) {
        return {};
    }

    float dist = l2_distance(query, storage.get_node(entry_point).data);
    candidates.push({dist, entry_point});
    results.push({dist, entry_point});
    visited.insert(entry_point);

    while(!candidates.empty()) {
        DistancePair current = candidates.top();
        candidates.pop();

        float farthest_result_distance = results.top().first;

        if (current.first > farthest_result_distance && results.size() >= k) {
            break;
        }

        uint32_t current_id = current.second;
        const Node& current_node = storage.get_node(current_id);

        for(uint32_t neighbor : current_node.neighbors_by_layer[0]) {
            if(visited.count(neighbor)) {
                continue;
            }
            visited.insert(neighbor);

            float neighbor_dist = l2_distance(query, storage.get_node(neighbor).data);
            if(neighbor_dist <= farthest_result_distance || results.size() < k) {
                candidates.push({neighbor_dist, neighbor});
                results.push({neighbor_dist, neighbor});

                if(results.size() > k) {
                    results.pop();
                }
            }
        }
        
    }

    vector<DistancePair> result_list;
    result_list.reserve(results.size());
    while(!results.empty()) {
        result_list.push_back(results.top());
        results.pop();
    }

    return result_list;
}

void NSW::insert(const vector<float>& data) {
    uint32_t new_node_id = storage.add_node(data, 0);

    if(!has_entry_point) {
        entry_point = new_node_id;
        has_entry_point = true;
        return;
    }

    vector<DistancePair> results = search(data, M, M);

    Node& new_node = storage.get_node(new_node_id);
    
    for(const auto& [distance   , neighbor_id] : results) {
        new_node.neighbors_by_layer[0].push_back(neighbor_id);
        storage.get_node(neighbor_id).neighbors_by_layer[0].push_back(new_node_id);
    }

}

