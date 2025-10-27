#pragma once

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

float l2_distance(const vector<float>& vec1, const vector<float>& vec2);

struct Node {
    uint32_t id;

    vector<float> data;

    vector<vector<uint32_t>> neighbors_by_layer;

    Node(uint32_t id, const vector<float>& data, int max_level) {
        this->id = id;
        this->data = data;
        neighbors_by_layer.resize(max_level + 1);
    }
};

class NodeStorage {
public:

    vector<Node> nodes;

    uint32_t add_node(const vector<float>& data, int max_level){
        uint32_t id = nodes.size();
        nodes.push_back(Node(id, data, max_level));
        return id;
    }

    Node& get_node(uint32_t id){
        return nodes[id];
    }

    const Node& get_node(uint32_t id) const {
        return nodes[id];
    }

    size_t size() const {
        return nodes.size();
    }
};

