#ifndef NETSIM_PACKET_H
#define NETSIM_PACKET_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace netsim {

constexpr std::uint16_t kEthertypeIPv4 = 0x0800;
constexpr std::array<std::uint8_t, 6> kBroadcastMac{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

#pragma pack(push, 1)
struct EthernetHeader {
  std::array<std::uint8_t, 6> dst_mac{};
  std::array<std::uint8_t, 6> src_mac{};
  std::uint16_t ethertype{0};
};

struct IPHeader {
  std::uint8_t version_ihl{0x45};
  std::uint8_t tos{0};
  std::uint16_t total_length{0};
  std::uint16_t identification{0};
  std::uint16_t flags_fragment{0};
  std::uint8_t ttl{64};
  std::uint8_t protocol{17};
  std::uint16_t checksum{0};
  std::uint32_t src_ip{0};
  std::uint32_t dst_ip{0};
};
#pragma pack(pop)

struct Packet {
  EthernetHeader eth{};
  IPHeader ip{};
  std::vector<std::uint8_t> payload{};

  static Packet make_ipv4_udp(std::uint32_t src_ip, std::uint32_t dst_ip, const std::vector<std::uint8_t>& pl);

  std::string to_string() const;
};

std::uint16_t ipv4_header_checksum(const IPHeader& h);

bool mac_equals(const std::array<std::uint8_t, 6>& a, const std::array<std::uint8_t, 6>& b);

std::string mac_to_str(const std::array<std::uint8_t, 6>& m);

bool parse_mac(const std::string& s, std::array<std::uint8_t, 6>* out);

std::uint32_t parse_ipv4(const std::string& s);

std::string ipv4_to_str(std::uint32_t ip);

}  // namespace netsim

#endif
