#include "routing_table.h"

#include "packet.h"

namespace netsim {

void RoutingTable::add_route(std::uint32_t prefix, int prefix_len, std::uint32_t next_hop, int if_index) {
  if (prefix_len < 0 || prefix_len > 32) {
    return;
  }
  Node* n = root_.get();
  for (int b = 0; b < prefix_len; ++b) {
    int bit = (static_cast<std::uint32_t>(prefix) >> (31 - b)) & 1;
    if (bit == 0) {
      if (!n->zero) {
        n->zero = std::make_unique<Node>();
      }
      n = n->zero.get();
    } else {
      if (!n->one) {
        n->one = std::make_unique<Node>();
      }
      n = n->one.get();
    }
  }
  n->has_route = true;
  n->next_hop = next_hop;
  n->if_index = if_index;
}

RouteResult RoutingTable::lookup(std::uint32_t dst_ip) const {
  RouteResult best{};
  const Node* n = root_.get();
  if (n->has_route) {
    best.found = true;
    best.next_hop = n->next_hop;
    best.if_index = n->if_index;
  }
  for (int b = 0; b < 32 && n; ++b) {
    int bit = (dst_ip >> (31 - b)) & 1;
    n = (bit == 0) ? n->zero.get() : n->one.get();
    if (!n) {
      break;
    }
    if (n->has_route) {
      best.found = true;
      best.next_hop = n->next_hop;
      best.if_index = n->if_index;
    }
  }
  return best;
}

bool RoutingTable::erase_route(Node* n, std::uint32_t prefix, int prefix_len, int depth, bool* removed) {
  if (!n) {
    return true;
  }
  if (depth == prefix_len) {
    if (n->has_route) {
      n->has_route = false;
      *removed = true;
    }
  } else {
    int bit = (prefix >> (31 - depth)) & 1;
    Node* child = (bit == 0) ? n->zero.get() : n->one.get();
    if (!child) {
      return true;
    }
    bool empty_after = erase_route(child, prefix, prefix_len, depth + 1, removed);
    if (empty_after) {
      if (bit == 0) {
        n->zero.reset();
      } else {
        n->one.reset();
      }
    }
  }
  bool no_children = !n->zero && !n->one;
  return !n->has_route && no_children;
}

bool RoutingTable::remove_route(std::uint32_t prefix, int prefix_len) {
  bool removed = false;
  static_cast<void>(RoutingTable::erase_route(root_.get(), prefix, prefix_len, 0, &removed));
  return removed;
}

void RoutingTable::print_walk(const Node* n, const std::string& path, std::ostream& os, const std::string& indent) {
  if (!n) {
    return;
  }
  if (n->has_route) {
    os << indent << path << " -> nh " << ipv4_to_str(n->next_hop) << " if" << n->if_index << '\n';
  }
  RoutingTable::print_walk(n->zero.get(), path + "0", os, indent);
  RoutingTable::print_walk(n->one.get(), path + "1", os, indent);
}

void RoutingTable::print_table(std::ostream& os, const std::string& indent) const {
  RoutingTable::print_walk(root_.get(), "", os, indent);
}

}  // namespace netsim
