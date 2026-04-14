#ifndef NETSIM_ROUTER_H
#define NETSIM_ROUTER_H

#include <array>
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include "arp.h"
#include "packet.h"
#include "routing_table.h"

namespace netsim {

enum class ForwardAction { Drop, Forward };

struct ForwardResult {
  ForwardAction action{ForwardAction::Drop};
  int out_if{-1};
  Packet packet{};
  std::string reason{};
  std::uint32_t next_hop{0};
};

class Router {
 public:
  struct Interface {
    std::string name;
    int index{0};
    std::uint32_t ip{0};
    std::array<std::uint8_t, 6> mac{};
  };

  void add_interface(Interface iface);
  void add_route(std::uint32_t prefix, int len, std::uint32_t next_hop, int if_index);
  void add_arp(std::uint32_t ip, const std::array<std::uint8_t, 6>& mac);

  const Interface* find_interface(int idx) const;
  const Interface* find_interface_by_name(const std::string& name) const;

  ForwardResult receive_packet(Packet p, int in_if_index, std::ostream& log);

  RoutingTable& routing_table() { return rt_; }
  const RoutingTable& routing_table() const { return rt_; }

 private:
  std::vector<Interface> ifaces_;
  RoutingTable rt_;
  ArpTable arp_;
};

}  // namespace netsim

#endif
