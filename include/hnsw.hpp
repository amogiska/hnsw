#pragma once

#include "hnsw_core.hpp"

using namespace std;

class HNSW {

public:
   using DistancePair = pair<float, uint32_t>;

   NodeStorage storage;
   uint32_t entry_point_id;
   bool has_entry_point;
   int max_level;

   size_t M;
   size_t M_max0;
   size_t ef_construction;
   double mL;

   mt19937 rng;
   uniform_real_distribution<double> uniform_dist;

   HNSW(size_t M, size_t M_max0, size_t ef_construction, double mL);

   void insert(const vector<float>& data);

   vector<DistancePair> search(const vector<float>& query, size_t k, size_t ef = 100) const;

private:
    int get_random_level();

    vector<DistancePair> search_layer(const vector<float>& query, uint32_t entry_point, size_t layer_num, size_t ef) const;

    void prune_connections(uint32_t node_id, size_t layer_num, size_t max_connections);
};