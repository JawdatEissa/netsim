# netsim

Discrete-event **L2/L3** network simulator: learning **switch**, **router** forwarding (L2 accept, TTL, LPM, ARP rewrite), **binary trie** routing table, and JSON **topologies**.

Inspired by how network operating systems like **Arista EOS** perform Ethernet switching and IPv4 forwarding (highly simplified, for learning).

## Requirements

- Linux or WSL2, CMake 3.16+, C++17 compiler, pthread.

## Build

```bash
make        # wraps CMake Release build
make test
```

Or:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Run

```bash
./build/netsim --topology configs/simple_triangle.json --trace
```

Optional `demo` block in the JSON drives a sample flow (see `configs/simple_triangle.json`).

## Layout

- `include/` — headers (`packet`, `routing_table`, `arp`, `switch`, `router`, `topology`, `simulator`)
- `src/` — implementations + CLI
- `tests/` — GoogleTest
- `configs/` — example topologies

## What I learned

- Longest-prefix match maps cleanly to a **32-level binary trie**.
- Separating **local delivery** (next hop equals destination) avoids bouncing packets on a single link when no LAN host model exists.
- A **priority queue** of simulation events keeps time ordering deterministic with a monotonic sequence tie-breaker.
