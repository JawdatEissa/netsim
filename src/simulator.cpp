#include "simulator.h"

#include <sstream>

namespace netsim {

void Simulator::log_line(const std::string& s) { lines_.push_back(s); }

void Simulator::push_event(double time_ms, std::function<void()> fn) {
  Event e;
  e.time = time_ms;
  e.seq = ++seq_;
  e.fn = std::move(fn);
  q_.push(std::move(e));
}

int Simulator::resolve_router_if_index(Router* r, const std::string& port_name) const {
  const Router::Interface* iface = r->find_interface_by_name(port_name);
  return iface ? iface->index : -1;
}

const TopologyLink* Simulator::find_link_from(const std::string& router,
                                              const std::string& if_name) const {
  for (const auto& L : topo_->links) {
    if (L.a.device == router && L.a.port == if_name) {
      return &L;
    }
    if (L.b.device == router && L.b.port == if_name) {
      return &L;
    }
  }
  return nullptr;
}

void Simulator::inject_router(const std::string& router_id, int in_if, Packet p, double time_ms) {
  push_event(time_ms, [this, router_id, in_if, pkt = std::move(p), time_ms]() mutable {
    process_router_hop(router_id, in_if, std::move(pkt), time_ms);
  });
}

void Simulator::process_router_hop(const std::string& router_id, int in_if, Packet p, double time_ms) {
  Router* r = topo_->find_router(router_id);
  if (!r) {
    log_line("unknown router " + router_id);
    return;
  }
  std::ostringstream log;
  ForwardResult fr = r->receive_packet(p, in_if, log);
  if (trace_) {
    std::ostringstream line;
    line << '[' << time_ms << "ms] " << router_id << " in_if " << in_if << ' ' << log.str();
    log_line(line.str());
  }
  if (fr.action != ForwardAction::Forward) {
    return;
  }
  if (fr.next_hop == fr.packet.ip.dst_ip) {
    if (trace_) {
      std::ostringstream line;
      line << '[' << time_ms << "ms] " << router_id << " | delivered " << ipv4_to_str(fr.packet.ip.dst_ip)
           << '\n';
      log_line(line.str());
    }
    return;
  }
  const Router::Interface* out = r->find_interface(fr.out_if);
  if (!out) {
    return;
  }
  const TopologyLink* lk = find_link_from(router_id, out->name);
  if (!lk) {
    log_line("no link for " + router_id + " port " + out->name);
    return;
  }
  std::string peer_dev;
  std::string peer_port;
  if (lk->a.device == router_id && lk->a.port == out->name) {
    peer_dev = lk->b.device;
    peer_port = lk->b.port;
  } else {
    peer_dev = lk->a.device;
    peer_port = lk->a.port;
  }
  Router* pr = topo_->find_router(peer_dev);
  if (!pr) {
    log_line("peer not a router: " + peer_dev);
    return;
  }
  int pin = resolve_router_if_index(pr, peer_port);
  if (pin < 0) {
    log_line("bad peer if " + peer_dev + ' ' + peer_port);
    return;
  }
  double next_t = time_ms + lk->latency_ms;
  Packet nxt = std::move(fr.packet);
  push_event(next_t, [this, peer_dev, pin, nxt = std::move(nxt), next_t]() mutable {
    process_router_hop(peer_dev, pin, std::move(nxt), next_t);
  });
}

void Simulator::run(double end_time_ms) {
  while (!q_.empty()) {
    Event e = q_.top();
    if (e.time > end_time_ms) {
      break;
    }
    q_.pop();
    e.fn();
  }
}

}  // namespace netsim
