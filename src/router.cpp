#include "router.h"

namespace netsim {

void Router::add_interface(Interface iface) {
  ifaces_.push_back(std::move(iface));
}

void Router::add_route(std::uint32_t prefix, int len, std::uint32_t next_hop, int if_index) {
  rt_.add_route(prefix, len, next_hop, if_index);
}

void Router::add_arp(std::uint32_t ip, const std::array<std::uint8_t, 6>& mac) {
  arp_.add_entry(ip, mac);
}

const Router::Interface* Router::find_interface(int idx) const {
  for (const auto& i : ifaces_) {
    if (i.index == idx) {
      return &i;
    }
  }
  return nullptr;
}

const Router::Interface* Router::find_interface_by_name(const std::string& name) const {
  for (const auto& i : ifaces_) {
    if (i.name == name) {
      return &i;
    }
  }
  return nullptr;
}

ForwardResult Router::receive_packet(Packet p, int in_if_index, std::ostream& log) {
  ForwardResult r{};
  const Interface* in = find_interface(in_if_index);
  if (!in) {
    r.reason = "invalid_in_if";
    log << "drop: invalid interface index " << in_if_index << '\n';
    return r;
  }
  const bool dst_ok =
      mac_equals(p.eth.dst_mac, in->mac) || mac_equals(p.eth.dst_mac, kBroadcastMac);
  if (!dst_ok) {
    r.reason = "not_for_us";
    log << "drop: dst mac not local\n";
    return r;
  }
  if (p.eth.ethertype != kEthertypeIPv4) {
    r.reason = "not_ipv4";
    log << "drop: ethertype not IPv4\n";
    return r;
  }
  if (p.ip.ttl <= 1) {
    r.reason = "ttl_expired";
    log << "drop: ttl expired\n";
    return r;
  }
  p.ip.ttl = static_cast<std::uint8_t>(p.ip.ttl - 1);

  RouteResult route = rt_.lookup(p.ip.dst_ip);
  if (!route.found) {
    r.reason = "no_route";
    log << "drop: no route to " << ipv4_to_str(p.ip.dst_ip) << '\n';
    return r;
  }
  const Interface* out = find_interface(route.if_index);
  if (!out) {
    r.reason = "bad_if";
    log << "drop: route references missing if " << route.if_index << '\n';
    return r;
  }
  auto nh_mac = arp_.resolve(route.next_hop);
  if (!nh_mac) {
    r.reason = "arp_miss";
    log << "drop: arp miss for " << ipv4_to_str(route.next_hop) << '\n';
    return r;
  }
  p.eth.src_mac = out->mac;
  p.eth.dst_mac = *nh_mac;
  r.action = ForwardAction::Forward;
  r.out_if = out->index;
  r.packet = std::move(p);
  r.reason = "ok";
  r.next_hop = route.next_hop;
  log << "forward: out_if " << out->name << " nh " << ipv4_to_str(route.next_hop) << " dst_mac "
      << mac_to_str(*nh_mac) << '\n';
  return r;
}

}  // namespace netsim
