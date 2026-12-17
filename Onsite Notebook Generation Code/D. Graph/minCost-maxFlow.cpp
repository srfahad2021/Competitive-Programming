struct MCMF {// SPFA based, supports negative costs (no negative cycles)
  struct E { int to; ll cap, cost; };
  vector<E> e; vector<vi> g; int n;
  MCMF(int n) : g(n), n(n) {}
  // Adds a directed edge u -> v with capacity/cost and its reverse residual edge in O(1) amortized time.
  void add(int u, int v, ll cap, ll cost) {
    g[u].pb(e.size()); e.pb({v, cap, cost}); g[v].pb(e.size()); e.pb({u, 0, -cost});
  }
  // Repeatedly finds minimum-cost augmenting paths via SPFA and pushes flow in O(F * V * E) worst-case time (F = pushed flow).
  pll run(int s, int t, ll need = INF) {// returns {flow, cost}; stops at `need` flow
    ll flow = 0, cost = 0;
    while (flow < need) {
      vector<ll> d(n, INF); vi inq(n), pe(n, -1); deque<int> q{s}; d[s] = 0;
      while (!q.empty()) {
        int u = q.front(); q.pop_front(); inq[u] = 0;
        for (int id : g[u]) {
          auto &ed = e[id];
          if (ed.cap > 0 && d[u] + ed.cost < d[ed.to]) {
            d[ed.to] = d[u] + ed.cost; pe[ed.to] = id;
            if (!inq[ed.to]) { inq[ed.to] = 1; q.pb(ed.to); }
          }
        }
      }
      if (d[t] >= INF) break;
      ll f = need - flow;
      for (int v = t; v != s; v = e[pe[v] ^ 1].to) f = min(f, e[pe[v]].cap);
      for (int v = t; v != s; v = e[pe[v] ^ 1].to) { e[pe[v]].cap -= f; e[pe[v] ^ 1].cap += f; }
      flow += f; cost += f * d[t];
    }
    return {flow, cost};
  }
};
