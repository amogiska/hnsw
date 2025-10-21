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

struct Node {
    vector<float> data;

    int max_level;

    vector<Node*> neighbors;

    Node(vector<float> data) {
        this->data = data;
        this->max_level = 0;
        this->neighbors = {};
    }
};

inline float distance(const Node& node1, const Node& node2) {
    if(node1.data.size() != node2.data.size()) {
        throw invalid_argument("Nodes have different dimensions");
    }
    float dist = 0;
    for(int i = 0; i < node1.data.size(); i++) {
        dist += (node1.data[i] - node2.data[i]) * (node1.data[i] - node2.data[i]);
    }
    return sqrt(dist);
}

