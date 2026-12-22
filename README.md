# Huntech

An in-memory system, written in C++14, that tracks hunters and the squads they belong to. Squads can duel, absorb one another, and be ranked by strength. All the data structures are implemented from scratch, without STL containers.

Built by Ariel Adler ([Ari-9220](https://github.com/Ari-9220)) and Gil ([Gil-Shahar](https://github.com/Gil-Shahar)) for the Data Structures course at the Technion (winter 2025-26).

## Data structures

| Structure | Used for | File |
|---|---|---|
| Two AVL trees that also store subtree sizes, for rank queries | Finding a squad by ID, and finding the i-th squad by strength | `src/SearchTree.h` |
| Hash table with chaining that doubles when full | Finding a hunter by ID | `src/hash_map.h` |
| Union-find with union by size and path compression | Merging squads while keeping each hunter's history | `src/Hunter.cpp`, `src/Huntech26a2.cpp` |

The main challenge is merging two squads without visiting their members. Each union-find node stores its fight count and ability total relative to its parent, so a duel or a merge updates only the roots, and a hunter's real values are computed along the path to the root.

## Complexity

`k` is the number of squads and `n` the number of hunters.

| Operation | Time |
|---|---|
| Add or remove a squad, duel, get a squad's experience, get the i-th squad | O(log k) worst case |
| Add a hunter | O(log k) amortized, on average |
| Merge two squads | O(log k) |
| Get a hunter's fights or partial ability | O(log* n) amortized, on average |

## Build and run

```
make
./huntech < examples/demo.in
make test
```

## Credits

The course staff wrote `src/main26a2.cpp` (the command reader), `src/wet2util.h` (shared types) and the public interface of the `Huntech` class. The rest is our implementation.
