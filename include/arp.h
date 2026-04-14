#ifndef NETSIM_ARP_H
#define NETSIM_ARP_H

#include <array>
#include <cstdint>
#include <optional>

namespace netsim {

class ArpTable {
 public:
  void add_entry(std::uint32_t ip, const std::array<std::uint8_t, 6>& mac);
  std::optional<std::array<std::uint8_t, 6>> resolve(std::uint32_t ip) const;

 private:
  struct Entry {
    std::uint32_t ip{0};
    std::array<std::uint8_t, 6> mac{};
  };
  static constexpr int kMax = 256;
  int count_{0};
  Entry entries_[kMax]{};
};

}  // namespace netsim

#endif
