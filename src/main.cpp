#include <fstream>
#include <iostream>
#include <string>

#include <nlohmann/json.hpp>

#include "packet.h"
#include "simulator.h"
#include "topology.h"

int main(int argc, char** argv) {
  std::string topo_path;
  bool trace = false;
  for (int i = 1; i < argc; ++i) {
    std::string a = argv[i];
    if (a == "--trace") {
      trace = true;
    } else if (a == "--topology" && i + 1 < argc) {
      topo_path = argv[++i];
    } else if (a == "-h" || a == "--help") {
      std::cout << "usage: netsim --topology <file.json> [--trace]\n";
      return 0;
    }
  }
  if (topo_path.empty()) {
    std::cerr << "missing --topology\n";
    return 1;
  }

  try {
    netsim::Topology t = netsim::Topology::load_file(topo_path);
    netsim::Simulator sim(&t);
    sim.set_trace(trace);

    std::ifstream in(topo_path);
    nlohmann::json j;
    in >> j;
    if (j.contains("demo")) {
      const auto& d = j["demo"];
      std::string rid = d.at("router").get<std::string>();
      int in_if = d.at("in_if").get<int>();
      netsim::Packet p = netsim::Packet::make_ipv4_udp(
          netsim::parse_ipv4(d.at("src_ip").get<std::string>()),
          netsim::parse_ipv4(d.at("dst_ip").get<std::string>()), {});
      static_cast<void>(netsim::parse_mac(d.at("dst_mac").get<std::string>(), &p.eth.dst_mac));
      static_cast<void>(netsim::parse_mac(d.at("src_mac").get<std::string>(), &p.eth.src_mac));
      double t0 = d.value("time_ms", 0.0);
      sim.inject_router(rid, in_if, std::move(p), t0);
      sim.run(d.value("end_ms", 10.0));
    }

    if (trace) {
      for (const auto& line : sim.trace_lines()) {
        std::cout << line << '\n';
      }
    }
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}
