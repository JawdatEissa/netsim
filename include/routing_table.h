#ifndef NETSIM_ROUTING_TABLE_H
#define NETSIM_ROUTING_TABLE_H

#include <cstdint>
#include <memory>
#include <ostream>
#include <string>

namespace netsim {

struct RouteResult {
  bool found{false};
  std::uint32_t next_hop{0};
  int if_index{-1};
};

/** Longest-prefix match using a binary trie (MSB first). */
class RoutingTable {
  struct Node {
    std::unique_ptr<Node> zero;
    std::unique_ptr<Node> one;
    bool has_route{false};
    std::uint32_t next_hop{0};
    int if_index{-1};
  };

  std::unique_ptr<Node> root_{std::make_unique<Node>()};

  static bool erase_route(Node* n, std::uint32_t prefix, int prefix_len, int depth, bool* removed);
  static void print_walk(const Node* n, const std::string& path, std::ostream& os, const std::string& indent);

 public:
  void add_route(std::uint32_t prefix, int prefix_len, std::uint32_t next_hop, int if_index);
  RouteResult lookup(std::uint32_t dst_ip) const;
  bool remove_route(std::uint32_t prefix, int prefix_len);
  void print_table(std::ostream& os, const std::string& indent = {}) const;
};

}  // namespace netsim

#endif
