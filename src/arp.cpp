#include "arp.h"

namespace netsim {

void ArpTable::add_entry(std::uint32_t ip, const std::array<std::uint8_t, 6>& mac) {
  for (int i = 0; i < count_; ++i) {
    if (entries_[i].ip == ip) {
      entries_[i].mac = mac;
      return;
    }
  }
  if (count_ < kMax) {
    entries_[count_].ip = ip;
    entries_[count_].mac = mac;
    ++count_;
  }
}

std::optional<std::array<std::uint8_t, 6>> ArpTable::resolve(std::uint32_t ip) const {
  for (int i = 0; i < count_; ++i) {
    if (entries_[i].ip == ip) {
      return entries_[i].mac;
    }
  }
  return std::nullopt;
}

}  // namespace netsim
