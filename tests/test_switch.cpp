#include <gtest/gtest.h>

#include "packet.h"
#include "switch.h"

TEST(Switch, FloodUnknown) {
  netsim::Switch sw(4);
  sw.set_sim_time(0);
  netsim::Packet p = netsim::Packet::make_ipv4_udp(1, 2, {});
  p.eth.src_mac = {1, 2, 3, 4, 5, 6};
  p.eth.dst_mac = {0x10, 0, 0, 0, 0, 1};
  auto outs = sw.process_frame(1, p);
  bool saw_flood = false;
  for (const auto& pr : outs) {
    if (pr.first == 0) {
      saw_flood = true;
    }
  }
  EXPECT_TRUE(saw_flood);
}

TEST(Switch, LearnForward) {
  netsim::Switch sw(4);
  sw.set_sim_time(0);
  netsim::Packet a = netsim::Packet::make_ipv4_udp(1, 2, {});
  a.eth.src_mac = {1, 1, 1, 1, 1, 1};
  a.eth.dst_mac = netsim::kBroadcastMac;
  static_cast<void>(sw.process_frame(1, a));
  netsim::Packet b = netsim::Packet::make_ipv4_udp(1, 2, {});
  b.eth.src_mac = {2, 2, 2, 2, 2, 2};
  b.eth.dst_mac = {1, 1, 1, 1, 1, 1};
  auto outs = sw.process_frame(2, b);
  ASSERT_EQ(outs.size(), 1u);
  EXPECT_EQ(outs[0].first, 1);
}
