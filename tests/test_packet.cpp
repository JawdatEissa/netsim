#include <gtest/gtest.h>

#include "packet.h"

TEST(Packet, ParseIpv4Mac) {
  EXPECT_EQ(netsim::parse_ipv4("10.0.0.1"), 0x0A000001u);
  std::array<std::uint8_t, 6> m{};
  ASSERT_TRUE(netsim::parse_mac("aa:bb:cc:dd:ee:ff", &m));
  EXPECT_EQ(m[0], 0xAA);
  EXPECT_EQ(m[5], 0xFF);
}

TEST(Packet, MakeUdp) {
  auto p = netsim::Packet::make_ipv4_udp(netsim::parse_ipv4("10.0.0.1"), netsim::parse_ipv4("10.0.0.2"),
                                         std::vector<std::uint8_t>{1, 2, 3});
  EXPECT_EQ(p.ip.src_ip, netsim::parse_ipv4("10.0.0.1"));
  EXPECT_EQ(p.ip.dst_ip, netsim::parse_ipv4("10.0.0.2"));
  EXPECT_EQ(p.eth.ethertype, netsim::kEthertypeIPv4);
}

TEST(Packet, ChecksumNonZero) {
  netsim::IPHeader h{};
  h.version_ihl = 0x45;
  h.total_length = 20;
  h.ttl = 64;
  h.protocol = 17;
  h.src_ip = 0x0A000001;
  h.dst_ip = 0x0A000002;
  h.checksum = 0;
  std::uint16_t c = netsim::ipv4_header_checksum(h);
  EXPECT_NE(c, 0u);
}
