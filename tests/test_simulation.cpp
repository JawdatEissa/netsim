#include <gtest/gtest.h>

#include <string>

#include "packet.h"
#include "simulator.h"
#include "topology.h"

#ifndef NETSIM_TEST_CONFIG_DIR
#define NETSIM_TEST_CONFIG_DIR "configs"
#endif

TEST(Simulation, TwoHops) {
  std::string path = std::string(NETSIM_TEST_CONFIG_DIR) + "/simple_triangle.json";
  netsim::Topology t = netsim::Topology::load_file(path);
  netsim::Simulator sim(&t);
  sim.set_trace(true);
  netsim::Packet p = netsim::Packet::make_ipv4_udp(netsim::parse_ipv4("10.0.1.1"),
                                                   netsim::parse_ipv4("10.0.2.5"), {});
  static_cast<void>(netsim::parse_mac("00:00:00:00:01:01", &p.eth.dst_mac));
  static_cast<void>(netsim::parse_mac("00:00:00:00:09:09", &p.eth.src_mac));
  p.eth.ethertype = netsim::kEthertypeIPv4;
  sim.inject_router("R1", 0, std::move(p), 0.0);
  sim.run(10.0);
  EXPECT_GE(sim.trace_lines().size(), 1u);
}
