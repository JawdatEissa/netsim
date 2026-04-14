#include <gtest/gtest.h>

#include "packet.h"
#include "routing_table.h"

TEST(RoutingTable, ExactAndLpm) {
  netsim::RoutingTable rt;
  rt.add_route(netsim::parse_ipv4("10.0.0.0"), 8, netsim::parse_ipv4("10.0.0.1"), 0);
  rt.add_route(netsim::parse_ipv4("10.0.1.0"), 24, netsim::parse_ipv4("10.0.0.2"), 1);
  auto r = rt.lookup(netsim::parse_ipv4("10.0.1.5"));
  ASSERT_TRUE(r.found);
  EXPECT_EQ(r.next_hop, netsim::parse_ipv4("10.0.0.2"));
  EXPECT_EQ(r.if_index, 1);
  auto r2 = rt.lookup(netsim::parse_ipv4("10.1.0.1"));
  ASSERT_TRUE(r2.found);
  EXPECT_EQ(r2.if_index, 0);
}

TEST(RoutingTable, DefaultRoute) {
  netsim::RoutingTable rt;
  rt.add_route(0, 0, netsim::parse_ipv4("1.1.1.1"), 3);
  auto r = rt.lookup(netsim::parse_ipv4("8.8.8.8"));
  ASSERT_TRUE(r.found);
  EXPECT_EQ(r.if_index, 3);
}

TEST(RoutingTable, NoMatch) {
  netsim::RoutingTable rt;
  rt.add_route(netsim::parse_ipv4("10.0.0.0"), 24, netsim::parse_ipv4("10.0.0.1"), 0);
  auto r = rt.lookup(netsim::parse_ipv4("11.0.0.1"));
  EXPECT_FALSE(r.found);
}
