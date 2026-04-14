#ifndef NETSIM_SIMULATOR_H
#define NETSIM_SIMULATOR_H

#include <cstdint>
#include <functional>
#include <queue>
#include <string>
#include <utility>
#include <vector>

#include "packet.h"
#include "topology.h"

namespace netsim {

class Simulator {
 public:
  explicit Simulator(Topology* topo) : topo_(topo) {}

  void set_trace(bool on) { trace_ = on; }
  const std::vector<std::string>& trace_lines() const { return lines_; }

  /** Schedule IPv4 packet arrival at router in_if (interface index) at time_ms. */
  void inject_router(const std::string& router_id, int in_if, Packet p, double time_ms);

  /** Run until no events remain or until end_time_ms. */
  void run(double end_time_ms);

 private:
  Topology* topo_{nullptr};
  bool trace_{false};
  std::vector<std::string> lines_;
  std::uint64_t seq_{0};

  struct Event {
    double time{0};
    std::uint64_t seq{0};
    std::function<void()> fn;
  };

  struct Cmp {
    bool operator()(const Event& a, const Event& b) const {
      if (a.time != b.time) {
        return a.time > b.time;
      }
      return a.seq > b.seq;
    }
  };

  std::priority_queue<Event, std::vector<Event>, Cmp> q_;

  void push_event(double time_ms, std::function<void()> fn);
  void log_line(const std::string& s);

  void process_router_hop(const std::string& router_id, int in_if, Packet p, double time_ms);

  int resolve_router_if_index(Router* r, const std::string& port_name) const;
  const TopologyLink* find_link_from(const std::string& router, const std::string& if_name) const;
};

}  // namespace netsim

#endif
