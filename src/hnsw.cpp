#include "../include/hnsw.hpp"
#include <algorithm>
#include <limits>
#include <random>
#include <cmath>

using namespace std;

HNSW::HNSW(size_t M, size_t M_max0, size_t ef_construction, double mL) : M(M), M_max0(M_max0), ef_construction(ef_construction), mL(mL) {
    this->max_level = -1;
    this->entry_point_id = 0;
    this->has_entry_point = false;
    this->rng.seed(chrono::system_clock::now().time_since_epoch().count());
    this->uniform_dist = uniform_real_distribution<double>(0.0, 1.0);
}

int HNSW::get_random_level() {
    return floor(-log(uniform_dist(rng)) * mL);
}

vector<HNSW::DistancePair> HNSW::search_layer(const vector<float>& query, uint32_t entry_point, size_t layer_num, size_t ef) const {
    priority_queue<DistancePair> results;
    priority_queue<DistancePair, vector<DistancePair>, greater<DistancePair>> candidates;
    unordered_set<uint32_t> visited;

    float dist = l2_distance(query, storage.get_node(entry_point).data);
    candidates.push({dist, entry_point});
    results.push({dist, entry_point});
    visited.insert(entry_point);

    // greedy search
    while(!candidates.empty()) {
        DistancePair current = candidates.top();
        candidates.pop();

        float farthest_result_distance = results.top().first;

        if (current.first > farthest_result_distance && results.size() >= ef) {
            break;
        }
        const Node& current_node = storage.get_node(current.second);
        for(uint32_t neighbor : current_node.neighbors_by_layer[layer_num]) {
            if(visited.count(neighbor)) {
                continue;
            }
            visited.insert(neighbor);

            float neighbor_dist = l2_distance(query, storage.get_node(neighbor).data);
            if(neighbor_dist < farthest_result_distance || results.size() < ef) {
                candidates.push({neighbor_dist, neighbor});

                results.push({neighbor_dist, neighbor});
                if(results.size() > ef) {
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
    reverse(result_list.begin(), result_list.end());
    return result_list;
}

void HNSW::prune_connections(uint32_t node_id, size_t layer_num, size_t max_connections) {
    Node& node = storage.get_node(node_id);
    vector<uint32_t>& neighbors = node.neighbors_by_layer[layer_num];
    if(neighbors.size() <= max_connections) {
        return;
    }
    priority_queue<DistancePair> heap;
    for(uint32_t neighbor : neighbors) {
        float dist = l2_distance(storage.get_node(neighbor).data, storage.get_node(node_id).data);
        heap.push({dist, neighbor});
    }

    while(heap.size() > max_connections) {
        heap.pop();
    }
    neighbors.clear();
    while(!heap.empty()) {
        neighbors.push_back(heap.top().second);
        heap.pop();
    }
}

void HNSW::insert(const vector<float>& data) {
    int new_level = get_random_level();
    uint32_t new_node_id = storage.add_node(data, new_level);
    Node& new_node = storage.get_node(new_node_id);

    if(!has_entry_point) {
        entry_point_id = new_node_id;
        max_level = new_level;
        has_entry_point = true;
        return;
    }
    
    uint32_t current_entry_point = entry_point_id;
    int current_max_level = max_level;

    // Greedy search through layers above the new node's level to find entry point
    for(int level = current_max_level; level > min(new_level, current_max_level); --level) {
        vector<DistancePair> results = search_layer(data, current_entry_point, level, 1);
        current_entry_point = results[0].second;
    }

    // add connections to neighbors for each level
    for (int level = min(new_level, current_max_level); level >= 0; --level) {
        vector<DistancePair> results = search_layer(data, current_entry_point, level, ef_construction);
        current_entry_point = results[0].second;

        size_t max_connections = (level == 0) ? M_max0 : M;
        size_t count = 0;
        for(const auto& [distance, neighbor_id] : results) {
            if(count++ >= max_connections) {
                break; // add only max_connections connections
            }
            // add connection to new node
            new_node.neighbors_by_layer[level].push_back(neighbor_id);

            // add connection to neighbor
            storage.get_node(neighbor_id).neighbors_by_layer[level].push_back(new_node_id);

            // prune connections
            prune_connections(neighbor_id, level, max_connections);
        }
        // prune connections of new node
        prune_connections(new_node_id, level, max_connections);
    }

    // update entry point if needed
    if(new_level > max_level) {
        entry_point_id = new_node_id;
        max_level = new_level;
    }
}

vector<HNSW::DistancePair> HNSW::search(const vector<float>& query, size_t k, size_t ef) const {
    if(!has_entry_point) {
        return {};
    }

    uint32_t current_entry_point_id = entry_point_id;

    // Greedy search from top layer down to layer 1 to find entry point for layer 0
    for(int level = max_level; level > 0; --level) {
        vector<DistancePair> results = search_layer(query, current_entry_point_id, level, 1);
        current_entry_point_id = results[0].second;
    }

    // Search at layer 0 with larger ef to find k nearest neighbors
    vector<DistancePair> results_0 = search_layer(query, current_entry_point_id, 0, ef);

    vector<DistancePair> result_list;
    result_list.reserve(min(k, results_0.size()));
    for(const auto& [distance, node_id] : results_0) {
        result_list.push_back({distance, node_id});
        if(result_list.size() >= k) {
            break;
        }
    }

    return result_list;
}