#include "packet.h"

#include <arpa/inet.h>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <sstream>

namespace netsim {

bool mac_equals(const std::array<std::uint8_t, 6>& a, const std::array<std::uint8_t, 6>& b) {
  return a == b;
}

std::string mac_to_str(const std::array<std::uint8_t, 6>& m) {
  std::ostringstream o;
  o << std::hex;
  for (std::size_t i = 0; i < m.size(); ++i) {
    if (i) {
      o << ':';
    }
    o << std::setw(2) << std::setfill('0') << static_cast<int>(m[i]);
  }
  return o.str();
}

bool parse_mac(const std::string& s, std::array<std::uint8_t, 6>* out) {
  unsigned a[6];
  int n = std::sscanf(s.c_str(), "%2x:%2x:%2x:%2x:%2x:%2x", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5]);
  if (n != 6) {
    return false;
  }
  for (int i = 0; i < 6; ++i) {
    (*out)[static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(a[i]);
  }
  return true;
}

std::uint32_t parse_ipv4(const std::string& s) {
  in_addr a {};
  if (inet_pton(AF_INET, s.c_str(), &a) != 1) {
    return 0;
  }
  return ntohl(a.s_addr);
}

std::string ipv4_to_str(std::uint32_t ip) {
  in_addr a {};
  a.s_addr = htonl(ip);
  char buf[INET_ADDRSTRLEN];
  if (inet_ntop(AF_INET, &a, buf, sizeof(buf)) == nullptr) {
    return {};
  }
  return buf;
}

std::uint16_t ipv4_header_checksum(const IPHeader& h) {
  std::uint32_t sum = 0;
  const auto* bytes = reinterpret_cast<const std::uint8_t*>(&h);
  for (std::size_t i = 0; i + 1 < sizeof(IPHeader); i += 2) {
    std::uint16_t word = static_cast<std::uint16_t>((bytes[i] << 8) | bytes[i + 1]);
    sum += word;
    sum = (sum >> 16) + (sum & 0xFFFF);
  }
  sum = (sum >> 16) + sum;
  return static_cast<std::uint16_t>(~sum & 0xFFFF);
}

Packet Packet::make_ipv4_udp(std::uint32_t src_ip, std::uint32_t dst_ip,
                             const std::vector<std::uint8_t>& pl) {
  Packet p{};
  p.ip.version_ihl = 0x45;
  p.ip.ttl = 64;
  p.ip.protocol = 17;
  p.ip.src_ip = src_ip;
  p.ip.dst_ip = dst_ip;
  p.ip.total_length = static_cast<std::uint16_t>(sizeof(IPHeader) + pl.size());
  p.ip.checksum = 0;
  p.payload = pl;
  p.eth.ethertype = kEthertypeIPv4;
  return p;
}

std::string Packet::to_string() const {
  std::ostringstream o;
  o << "eth dst=" << mac_to_str(eth.dst_mac) << " src=" << mac_to_str(eth.src_mac)
    << " type=0x" << std::hex << static_cast<int>(eth.ethertype) << std::dec;
  o << " ip " << ipv4_to_str(ip.src_ip) << " -> " << ipv4_to_str(ip.dst_ip) << " ttl=" << static_cast<int>(ip.ttl);
  return o.str();
}

}  // namespace netsim
