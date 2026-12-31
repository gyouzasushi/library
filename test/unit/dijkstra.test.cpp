#define PROBLEM "http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_1_A"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <tuple>
#include <vector>

#include "graph/dijkstra.hpp"
using ll = long long;
constexpr ll INF = std::numeric_limits<ll>::max();
template <class F>
void check(const dijkstra<ll>& g, int n,
           const std::vector<std::tuple<int, int, ll>>& es,
           const std::vector<int>& ss, F f) {
    // 更新がなくなるまで全辺を緩和する
    std::vector<ll> dist(n, INF);
    for (int s : ss) dist[s] = 0;
    for (bool updated = true; updated;) {
        updated = false;
        for (auto [u, v, w] : es) {
            if (dist[u] == INF) continue;
            ll nd = f(dist[u], v, w);
            if (nd < dist[v]) {
                dist[v] = nd;
                updated = true;
            }
        }
    }
    for (int v = 0; v < n; v++) {
        assert(g.dist(v) == dist[v]);
        assert(g.reachable(v) == (dist[v] != INF));
        std::vector<int> path = g.path(v);
        if (dist[v] == INF) {
            assert(path.empty());
            assert(g.prev(v) == -1);
            continue;
        }
        assert(std::ranges::count(ss, path.front()) > 0);
        assert(path.back() == v);
        // 経路の各辺が距離を達成する
        for (int i = 0; i + 1 < int(path.size()); i++) {
            bool ok = false;
            for (auto [a, b, w] : es) {
                ok |= a == path[i] && b == path[i + 1] &&
                      f(dist[a], b, w) == dist[b];
            }
            assert(ok);
        }
    }
}
void stress(std::mt19937& rng) {
    const int n = 1 + rng() % 8;
    const int m = rng() % 20;
    dijkstra<ll> g(n);
    std::vector<std::tuple<int, int, ll>> es;
    for (int i = 0; i < m; i++) {
        int u = rng() % n, v = rng() % n;
        ll w = rng() % 10;
        g.add_edge(u, v, w);
        es.emplace_back(u, v, w);
    }
    std::vector<ll> c(n);
    for (ll& x : c) x = rng() % 30;
    std::vector<int> ss(rng() % 4);
    for (int& s : ss) s = rng() % n;
    auto add = [](ll d, int, ll w) { return d + w; };
    auto chmax = [&](ll d, int v, ll w) { return std::max(c[v], d + w); };
    int s = rng() % n;
    g.solve(s);
    check(g, n, es, {s}, add);
    g.solve(ss);
    check(g, n, es, ss, add);
    g.solve(ss, chmax);
    check(g, n, es, ss, chmax);
}
int main() {
    std::mt19937 rng(0);
    for (int i = 0; i < 10000; i++) stress(rng);
    std::cout << "Hello World\n";
}
