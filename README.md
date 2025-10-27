# NSW and HNSW Implementation

A C++ implementation of Navigable Small World (NSW) and Hierarchical Navigable Small World (HNSW) algorithms for approximate nearest neighbor search.

## About

This project provides efficient implementations of:
- **NSW (Navigable Small World)**: A proximity graph-based approach for approximate nearest neighbor search
- **HNSW (Hierarchical Navigable Small World)**: An extension of NSW using hierarchical layers for improved search performance

HNSW is one of the most efficient algorithms for approximate nearest neighbor search, offering sub-millisecond query times even with large datasets.

## Building

Compile the project using the provided Makefile:

```bash
make
```

This will create the executable in `build/nsw`.

## Running

Run the demo with default settings (1000 vectors):

```bash
make run
```

Or specify a custom number of vectors:

```bash
make run VECTORS=100
make run VECTORS=10000
```

## Parameters

The HNSW index is configured with the following parameters:
- **M**: Maximum number of connections per layer (16)
- **M_max0**: Maximum number of connections for layer 0 (32)
- **ef_construction**: Size of the dynamic candidate list during construction (200)
- **mL**: Normalization factor for level assignment (1/ln(2))

Search uses `ef=50` by default, which controls the size of the dynamic candidate list during search.

