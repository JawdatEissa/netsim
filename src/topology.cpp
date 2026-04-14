#include "topology.h"

#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

namespace netsim {

static std::array<std::uint8_t, 6> parse_mac_or_throw(const std::string& s) {
  std::array<std::uint8_t, 6> m{};
  if (!parse_mac(s, &m)) {
    throw std::runtime_error("bad mac: " + s);
  }
  return m;
}

Topology Topology::load_file(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    throw std::runtime_error("cannot open " + path);
  }
  nlohmann::json j;
  in >> j;
  Topology t;

  if (j.contains("routers")) {
    for (const auto& jr : j["routers"]) {
      auto r = std::make_unique<Router>();
      std::string id = jr.at("id").get<std::string>();
      for (const auto& ji : jr.at("interfaces")) {
        Router::Interface iface{};
        iface.name = ji.at("name").get<std::string>();
        iface.index = ji.at("index").get<int>();
        iface.ip = parse_ipv4(ji.at("ip").get<std::string>());
        iface.mac = parse_mac_or_throw(ji.at("mac").get<std::string>());
        r->add_interface(std::move(iface));
      }
      if (jr.contains("routes")) {
        for (const auto& jrte : jr["routes"]) {
          std::uint32_t pfx = parse_ipv4(jrte.at("prefix").get<std::string>());
          int len = jrte.at("len").get<int>();
          std::uint32_t nh = parse_ipv4(jrte.at("next_hop").get<std::string>());
          std::string ifn = jrte.at("if").get<std::string>();
          const Router::Interface* iface = r->find_interface_by_name(ifn);
          if (!iface) {
            throw std::runtime_error("route if not found: " + ifn);
          }
          r->add_route(pfx, len, nh, iface->index);
        }
      }
      if (jr.contains("arp")) {
        for (const auto& ja : jr["arp"]) {
          std::uint32_t ip = parse_ipv4(ja.at("ip").get<std::string>());
          auto mac = parse_mac_or_throw(ja.at("mac").get<std::string>());
          r->add_arp(ip, mac);
        }
      }
      t.routers[id] = std::move(r);
    }
  }

  if (j.contains("switches")) {
    for (const auto& js : j["switches"]) {
      std::string id = js.at("id").get<std::string>();
      int ports = js.at("ports").get<int>();
      t.switches[id] = std::make_unique<Switch>(ports);
    }
  }

  if (j.contains("links")) {
    for (const auto& jl : j["links"]) {
      TopologyLink L;
      L.a.device = jl.at("a").at("device").get<std::string>();
      L.a.port = jl.at("a").at("port").get<std::string>();
      L.b.device = jl.at("b").at("device").get<std::string>();
      L.b.port = jl.at("b").at("port").get<std::string>();
      L.latency_ms = jl.value("latency_ms", 0.0);
      t.links.push_back(L);
    }
  }

  return t;
}

Router* Topology::find_router(const std::string& id) {
  auto it = routers.find(id);
  return it == routers.end() ? nullptr : it->second.get();
}

Switch* Topology::find_switch(const std::string& id) {
  auto it = switches.find(id);
  return it == switches.end() ? nullptr : it->second.get();
}

}  // namespace netsim
