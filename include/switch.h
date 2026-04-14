#ifndef NETSIM_SWITCH_H
#define NETSIM_SWITCH_H

#include <array>
#include <cstdint>
#include <utility>
#include <vector>

#include "packet.h"

namespace netsim {

/** L2 learning switch: MAC table, flood on unknown unicast. */
class Switch {
 public:
  explicit Switch(int num_ports) : num_ports_(num_ports) {}

  void set_sim_time(double t) { now_ = t; }

  /**
   * Process frame arriving on in_port (1-based). Returns list of (out_port, packet) —
   * out_port == 0 means flood to all ports except in_port.
   */
  std::vector<std::pair<int, Packet>> process_frame(int in_port, const Packet& p);

  void set_age_seconds(double s) { age_sec_ = s; }

 private:
  int num_ports_{0};
  double now_{0};
  double age_sec_{300.0};

  struct MacEntry {
    std::array<std::uint8_t, 6> mac{};
    int port{0};
    double last_seen{0};
  };
  static constexpr int kMaxMac = 512;
  MacEntry table_[kMaxMac]{};
  int mac_count_{0};

  void learn(const std::array<std::uint8_t, 6>& mac, int port);
  int lookup_port(const std::array<std::uint8_t, 6>& mac) const;
  void expire_old();
};

}  // namespace netsim

#endif
