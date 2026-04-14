# Architecture

## Forwarding path (router)

1. Accept frame if Ethernet destination is the receiving interface MAC or broadcast.
2. Require EtherType IPv4.
3. Decrement TTL; drop at expiry (ICMP time-exceeded is not modeled).
4. **Longest-prefix match** on destination IPv4 address → next-hop IP and outbound interface index.
5. **ARP table** resolves next-hop MAC; on miss, drop (`arp_miss`).
6. Rewrite Ethernet source to the outbound interface MAC and destination to the resolved next-hop MAC.

## Simulation

- **Topology** loads routers, optional switches, and undirected **links** with latency (milliseconds).
- **Simulator** keeps a min-heap (STL `priority_queue`) of events ordered by time, then sequence.
- When the next hop equals the **final destination IP**, the packet is considered **delivered** on that router (stub for an attached host).

## JSON

Top-level keys:

- `routers[]`: `id`, `interfaces[]` (`name`, `ip`, `mac`, `index`), `routes[]` (`prefix`, `len`, `next_hop`, `if`), optional `arp[]`.
- `switches[]`: `id`, `ports`.
- `links[]`: `a`/`b` objects with `device` and `port`, optional `latency_ms`.
- Optional `demo` for the CLI (`router`, `in_if`, addresses, MACs, `time_ms`, `end_ms`).

`nlohmann/json` is pulled via CMake `FetchContent` at configure time.
