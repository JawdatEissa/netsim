#include <gtest/gtest.h>

#include <string>

#include "topology.h"

#ifndef NETSIM_TEST_CONFIG_DIR
#define NETSIM_TEST_CONFIG_DIR "configs"
#endif

TEST(Topology, LoadSimple) {
  std::string path = std::string(NETSIM_TEST_CONFIG_DIR) + "/simple_triangle.json";
  netsim::Topology t = netsim::Topology::load_file(path);
  ASSERT_NE(t.find_router("R1"), nullptr);
  ASSERT_NE(t.find_router("R2"), nullptr);
  EXPECT_EQ(t.links.size(), 1u);
}
