#include <gtest/gtest.h>

#include <sstream>

#include "packet.h"
#include "router.h"

static netsim::Router make_r1() {
  netsim::Router r;
  netsim::Router::Interface i0{"eth0", 0, netsim::parse_ipv4("10.0.0.1"), {}};
  static_cast<void>(netsim::parse_mac("00:00:00:00:01:01", &i0.mac));
  r.add_interface(i0);
  r.add_route(netsim::parse_ipv4("10.0.2.0"), 24, netsim::parse_ipv4("10.0.0.2"), 0);
  std::array<std::uint8_t, 6> nh{};
  static_cast<void>(netsim::parse_mac("00:00:00:00:02:02", &nh));
  r.add_arp(netsim::parse_ipv4("10.0.0.2"), nh);
  return r;
}

TEST(Router, ForwardOk) {
  netsim::Router r = make_r1();
  netsim::Packet p = netsim::Packet::make_ipv4_udp(netsim::parse_ipv4("10.0.1.1"),
                                                   netsim::parse_ipv4("10.0.2.5"), {});
  static_cast<void>(netsim::parse_mac("00:00:00:00:01:01", &p.eth.dst_mac));
  static_cast<void>(netsim::parse_mac("00:00:00:00:09:09", &p.eth.src_mac));
  p.eth.ethertype = netsim::kEthertypeIPv4;
  std::ostringstream log;
  netsim::ForwardResult fr = r.receive_packet(p, 0, log);
  ASSERT_EQ(fr.action, netsim::ForwardAction::Forward);
  EXPECT_EQ(fr.out_if, 0);
  std::array<std::uint8_t, 6> want{};
  static_cast<void>(netsim::parse_mac("00:00:00:00:02:02", &want));
  EXPECT_EQ(fr.packet.eth.dst_mac, want);
}

TEST(Router, TtlDrop) {
  netsim::Router r = make_r1();
  netsim::Packet p = netsim::Packet::make_ipv4_udp(netsim::parse_ipv4("10.0.1.1"),
                                                   netsim::parse_ipv4("10.0.2.5"), {});
  p.ip.ttl = 1;
  static_cast<void>(netsim::parse_mac("00:00:00:00:01:01", &p.eth.dst_mac));
  p.eth.ethertype = netsim::kEthertypeIPv4;
  std::ostringstream log;
  netsim::ForwardResult fr = r.receive_packet(p, 0, log);
  EXPECT_EQ(fr.action, netsim::ForwardAction::Drop);
}

TEST(Router, ArpMiss) {
  netsim::Router r = make_r1();
  netsim::RoutingTable& rt = r.routing_table();
  rt.add_route(netsim::parse_ipv4("10.0.3.0"), 24, netsim::parse_ipv4("10.0.0.99"), 0);
  netsim::Packet p = netsim::Packet::make_ipv4_udp(netsim::parse_ipv4("10.0.1.1"),
                                                   netsim::parse_ipv4("10.0.3.5"), {});
  static_cast<void>(netsim::parse_mac("00:00:00:00:01:01", &p.eth.dst_mac));
  p.eth.ethertype = netsim::kEthertypeIPv4;
  std::ostringstream log;
  netsim::ForwardResult fr = r.receive_packet(p, 0, log);
  EXPECT_EQ(fr.reason, "arp_miss");
}

TEST(Router, NoRoute) {
  netsim::Router r = make_r1();
  netsim::Packet p = netsim::Packet::make_ipv4_udp(netsim::parse_ipv4("10.0.1.1"),
                                                   netsim::parse_ipv4("11.0.0.1"), {});
  static_cast<void>(netsim::parse_mac("00:00:00:00:01:01", &p.eth.dst_mac));
  p.eth.ethertype = netsim::kEthertypeIPv4;
  std::ostringstream log;
  netsim::ForwardResult fr = r.receive_packet(p, 0, log);
  EXPECT_EQ(fr.reason, "no_route");
}
