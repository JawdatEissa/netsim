#include "switch.h"

namespace netsim {

void Switch::learn(const std::array<std::uint8_t, 6>& mac, int port) {
  for (int i = 0; i < mac_count_; ++i) {
    if (table_[i].mac == mac) {
      table_[i].port = port;
      table_[i].last_seen = now_;
      return;
    }
  }
  if (mac_count_ < kMaxMac) {
    table_[mac_count_].mac = mac;
    table_[mac_count_].port = port;
    table_[mac_count_].last_seen = now_;
    ++mac_count_;
  }
}

int Switch::lookup_port(const std::array<std::uint8_t, 6>& mac) const {
  for (int i = 0; i < mac_count_; ++i) {
    if (table_[i].mac == mac) {
      return table_[i].port;
    }
  }
  return -1;
}

void Switch::expire_old() {
  int w = 0;
  for (int i = 0; i < mac_count_; ++i) {
    if (now_ - table_[i].last_seen <= age_sec_) {
      table_[w++] = table_[i];
    }
  }
  mac_count_ = w;
}

std::vector<std::pair<int, Packet>> Switch::process_frame(int in_port, const Packet& p) {
  expire_old();
  learn(p.eth.src_mac, in_port);
  std::vector<std::pair<int, Packet>> out;
  const bool bcast = (p.eth.dst_mac == kBroadcastMac);
  if (bcast) {
    for (int port = 1; port <= num_ports_; ++port) {
      if (port != in_port) {
        out.emplace_back(port, p);
      }
    }
    return out;
  }
  int dst = lookup_port(p.eth.dst_mac);
  if (dst < 0) {
    out.emplace_back(0, p);
    return out;
  }
  if (dst != in_port) {
    out.emplace_back(dst, p);
  }
  return out;
}

}  // namespace netsim
