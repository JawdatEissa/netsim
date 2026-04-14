#ifndef NETSIM_TOPOLOGY_H
#define NETSIM_TOPOLOGY_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "router.h"
#include "switch.h"

namespace netsim {

struct LinkEndpoint {
  std::string device;
  std::string port;
};

struct TopologyLink {
  LinkEndpoint a;
  LinkEndpoint b;
  double latency_ms{0.0};
};

class Topology {
 public:
  std::unordered_map<std::string, std::unique_ptr<Router>> routers;
  std::unordered_map<std::string, std::unique_ptr<Switch>> switches;
  std::vector<TopologyLink> links;

  static Topology load_file(const std::string& path);

  Router* find_router(const std::string& id);
  Switch* find_switch(const std::string& id);
};

}  // namespace netsim

#endif
