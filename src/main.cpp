#include "../include/hnsw.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <queue>
#include <cstdlib>
#include <chrono>

using namespace std;

// Read vectors from .fvecs binary file
// Format: [dim (4 bytes)] [float values (dim × 4 bytes)] repeated
vector<vector<float>> read_fvecs(const string& filename, int max_vectors = -1) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cerr << "Error: Cannot open file " << filename << endl;
        return {};
    }
    
    vector<vector<float>> vectors;
    int count = 0;
    
    while (file.peek() != EOF) {
        if (max_vectors > 0 && count >= max_vectors) {
            break;
        }
        
        int dim;
        file.read(reinterpret_cast<char*>(&dim), sizeof(int));
        if (!file) break;
        
        vector<float> vec(dim);
        file.read(reinterpret_cast<char*>(vec.data()), dim * sizeof(float));
        if (!file) break;
        
        vectors.push_back(vec);
        count++;
    }
    
    file.close();
    return vectors;
}

int main(int argc, char* argv[]) {
    cout << "========================================" << endl;
    cout << "HNSW Vector Search Demo" << endl;
    cout << "========================================" << endl;
    
    int NUM_BASE_VECTORS = 1000;  // Default
    const int K = 10;
    const int EF_SEARCH = 50;  // Search parameter for HNSW
    
    if (argc > 1) {
        NUM_BASE_VECTORS = atoi(argv[1]);
        if (NUM_BASE_VECTORS <= 0) {
            cerr << "Error: Invalid number of vectors. Using default (1000)." << endl;
            NUM_BASE_VECTORS = 1000;
        }
    }
    
    cout << "\n[Step 1] Loading database vectors..." << endl;
    cout << "Reading up to " << NUM_BASE_VECTORS << " vectors from sift_base.fvecs" << endl;
    
    auto database = read_fvecs("sift_base.fvecs", NUM_BASE_VECTORS);
    
    if (database.empty()) {
        cerr << "Failed to load database vectors!" << endl;
        return 1;
    }
    
    int original_size = database.size();
    cout << " Loaded " << original_size << " vectors from file" << endl;
    
    // If requested more vectors than available, duplicate them
    if (NUM_BASE_VECTORS > original_size) {
        cout << " Requested " << NUM_BASE_VECTORS << " but only " << original_size << " available" << endl;
        cout << " Duplicating vectors to reach " << NUM_BASE_VECTORS << "..." << endl;
        
        while (database.size() < static_cast<size_t>(NUM_BASE_VECTORS)) {
            int idx = database.size() % original_size;
            database.push_back(database[idx]);
        }
        cout << " Database now has " << database.size() << " vectors (with duplicates)" << endl;
    }
    
    cout << " Each vector has " << database[0].size() << " dimensions" << endl;
    
    cout << "\n[Step 2] Building HNSW index..." << endl;
    cout << "Parameters: M=16, M_max0=32, ef_construction=200, mL=1/ln(2)" << endl;
    
    // Create HNSW index with standard parameters
    HNSW hnsw(16, 32, 200, 1.0 / log(2.0));
    
    auto build_start = chrono::high_resolution_clock::now();
    
    for (size_t i = 0; i < database.size(); i++) {
        hnsw.insert(database[i]);
        
        if (database.size() >= 10 && (i + 1) % (database.size() / 10) == 0) {
            cout << "  Progress: " << (i + 1) << "/" << database.size() << " vectors inserted" << endl;
        }
    }
    
    auto build_end = chrono::high_resolution_clock::now();
    auto build_duration = chrono::duration_cast<chrono::milliseconds>(build_end - build_start);
    double build_seconds = build_duration.count() / 1000.0;
    
    cout << " Index built with " << hnsw.storage.size() << " nodes" << endl;
    cout << " Build time: " << build_seconds << " seconds" << endl;
    cout << " Max level: " << hnsw.max_level << endl;
    
    cout << "\n[Step 3] Loading query vector..." << endl;
    cout << "Reading first query from sift_query.fvecs" << endl;
    
    auto queries = read_fvecs("sift_query.fvecs", 1);
    
    if (queries.empty()) {
        cerr << "Failed to load query vector!" << endl;
        return 1;
    }
    
    vector<float> query = queries[0];
    cout << " Loaded query vector (dimension: " << query.size() << ")" << endl;
    
    cout << "  First 5 values: [";
    for (int i = 0; i < 5 && i < static_cast<int>(query.size()); i++) {
        cout << query[i];
        if (i < 4) cout << ", ";
    }
    cout << ", ...]" << endl;
    
    cout << "\n[Step 4] Performing HNSW search..." << endl;
    cout << "Finding top " << K << " nearest neighbors (ef=" << EF_SEARCH << ")" << endl;
    
    auto search_start = chrono::high_resolution_clock::now();
    auto results = hnsw.search(query, K, EF_SEARCH);
    auto search_end = chrono::high_resolution_clock::now();
    
    auto search_duration = chrono::duration_cast<chrono::microseconds>(search_end - search_start);
    double search_ms = search_duration.count() / 1000.0;
    
    cout << "\n[Step 5] Results!" << endl;
    cout << "========================================" << endl;
    cout << "Top " << K << " Nearest Neighbors:" << endl;
    cout << "Search Time: " << search_ms << " ms" << endl;
    cout << "========================================" << endl;
    
    for (size_t i = 0; i < results.size(); i++) {
        cout << "Rank " << (i + 1) << ": ";
        cout << "Vector #" << results[i].second;
        cout << " (distance: " << results[i].first << ")";
        cout << endl;
    }
    
    return 0;
}
