---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/dijkstra.hpp
    title: "Dijkstra \u6CD5"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_1_A
    links:
    - http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_1_A
  bundledCode: "#line 1 \"test/unit/dijkstra.test.cpp\"\n#define PROBLEM \"http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_1_A\"\
    \n#include <algorithm>\n#include <cassert>\n#include <iostream>\n#include <limits>\n\
    #include <random>\n#include <tuple>\n#include <vector>\n\n#line 5 \"graph/dijkstra.hpp\"\
    \n#include <queue>\n#line 7 \"graph/dijkstra.hpp\"\ntemplate <class T> struct\
    \ dijkstra {\npublic:\n    dijkstra() : dijkstra(0) {\n    }\n    explicit dijkstra(int\
    \ n) : _n(n), g(n), _dist(n, inf), _prev(n, -1) {\n    }\n    void add_edge(int\
    \ from, int to, T w) {\n        assert(0 <= from && from < _n);\n        assert(0\
    \ <= to && to < _n);\n        g[from].emplace_back(to, w);\n    }\n    void solve(int\
    \ s) {\n        solve(std::vector<int>{s});\n    }\n    void solve(const std::vector<int>&\
    \ ss) {\n        solve(ss, [](T d, int, T w) { return d + w; });\n    }\n    template\
    \ <class F> void solve(const std::vector<int>& ss, F f) {\n        _dist.assign(_n,\
    \ inf);\n        _prev.assign(_n, -1);\n        std::priority_queue<std::pair<T,\
    \ int>, std::vector<std::pair<T, int>>,\n                            std::greater<std::pair<T,\
    \ int>>>\n            que;\n        for (int s : ss) {\n            assert(0 <=\
    \ s && s < _n);\n            _dist[s] = 0;\n            que.emplace(0, s);\n \
    \       }\n        while (!que.empty()) {\n            auto [d, u] = que.top();\n\
    \            que.pop();\n            if (_dist[u] < d) continue;\n           \
    \ for (auto [v, w] : g[u]) {\n                T nd = f(d, v, w);\n           \
    \     if (nd < _dist[v]) {\n                    _dist[v] = nd;\n             \
    \       _prev[v] = u;\n                    que.emplace(_dist[v], v);\n       \
    \         }\n            }\n        }\n    }\n    T dist(int v) const {\n    \
    \    assert(0 <= v && v < _n);\n        return _dist[v];\n    }\n    int prev(int\
    \ v) const {\n        assert(0 <= v && v < _n);\n        return _prev[v];\n  \
    \  }\n    bool reachable(int v) const {\n        assert(0 <= v && v < _n);\n \
    \       return _dist[v] != inf;\n    }\n    std::vector<int> path(int t) const\
    \ {\n        assert(0 <= t && t < _n);\n        if (_dist[t] == inf) return {};\n\
    \        std::vector<int> res;\n        for (int v = t; v != -1; v = _prev[v])\
    \ res.push_back(v);\n        std::ranges::reverse(res);\n        return res;\n\
    \    }\n\nprivate:\n    static constexpr T inf = std::numeric_limits<T>::max();\n\
    \    int _n;\n    std::vector<std::vector<std::pair<int, T>>> g;\n    std::vector<T>\
    \ _dist;\n    std::vector<int> _prev;\n};\n#line 11 \"test/unit/dijkstra.test.cpp\"\
    \nusing ll = long long;\nconstexpr ll INF = std::numeric_limits<ll>::max();\n\
    template <class F>\nvoid check(const dijkstra<ll>& g, int n,\n           const\
    \ std::vector<std::tuple<int, int, ll>>& es,\n           const std::vector<int>&\
    \ ss, F f) {\n    // \u66F4\u65B0\u304C\u306A\u304F\u306A\u308B\u307E\u3067\u5168\
    \u8FBA\u3092\u7DE9\u548C\u3059\u308B\n    std::vector<ll> dist(n, INF);\n    for\
    \ (int s : ss) dist[s] = 0;\n    for (bool updated = true; updated;) {\n     \
    \   updated = false;\n        for (auto [u, v, w] : es) {\n            if (dist[u]\
    \ == INF) continue;\n            ll nd = f(dist[u], v, w);\n            if (nd\
    \ < dist[v]) {\n                dist[v] = nd;\n                updated = true;\n\
    \            }\n        }\n    }\n    for (int v = 0; v < n; v++) {\n        assert(g.dist(v)\
    \ == dist[v]);\n        assert(g.reachable(v) == (dist[v] != INF));\n        std::vector<int>\
    \ path = g.path(v);\n        if (dist[v] == INF) {\n            assert(path.empty());\n\
    \            assert(g.prev(v) == -1);\n            continue;\n        }\n    \
    \    assert(std::ranges::count(ss, path.front()) > 0);\n        assert(path.back()\
    \ == v);\n        // \u7D4C\u8DEF\u306E\u5404\u8FBA\u304C\u8DDD\u96E2\u3092\u9054\
    \u6210\u3059\u308B\n        for (int i = 0; i + 1 < int(path.size()); i++) {\n\
    \            bool ok = false;\n            for (auto [a, b, w] : es) {\n     \
    \           ok |= a == path[i] && b == path[i + 1] &&\n                      f(dist[a],\
    \ b, w) == dist[b];\n            }\n            assert(ok);\n        }\n    }\n\
    }\nvoid stress(std::mt19937& rng) {\n    const int n = 1 + rng() % 8;\n    const\
    \ int m = rng() % 20;\n    dijkstra<ll> g(n);\n    std::vector<std::tuple<int,\
    \ int, ll>> es;\n    for (int i = 0; i < m; i++) {\n        int u = rng() % n,\
    \ v = rng() % n;\n        ll w = rng() % 10;\n        g.add_edge(u, v, w);\n \
    \       es.emplace_back(u, v, w);\n    }\n    std::vector<ll> c(n);\n    for (ll&\
    \ x : c) x = rng() % 30;\n    std::vector<int> ss(rng() % 4);\n    for (int& s\
    \ : ss) s = rng() % n;\n    auto add = [](ll d, int, ll w) { return d + w; };\n\
    \    auto chmax = [&](ll d, int v, ll w) { return std::max(c[v], d + w); };\n\
    \    int s = rng() % n;\n    g.solve(s);\n    check(g, n, es, {s}, add);\n   \
    \ g.solve(ss);\n    check(g, n, es, ss, add);\n    g.solve(ss, chmax);\n    check(g,\
    \ n, es, ss, chmax);\n}\nint main() {\n    std::mt19937 rng(0);\n    for (int\
    \ i = 0; i < 10000; i++) stress(rng);\n    std::cout << \"Hello World\\n\";\n\
    }\n"
  code: "#define PROBLEM \"http://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_1_A\"\
    \n#include <algorithm>\n#include <cassert>\n#include <iostream>\n#include <limits>\n\
    #include <random>\n#include <tuple>\n#include <vector>\n\n#include \"graph/dijkstra.hpp\"\
    \nusing ll = long long;\nconstexpr ll INF = std::numeric_limits<ll>::max();\n\
    template <class F>\nvoid check(const dijkstra<ll>& g, int n,\n           const\
    \ std::vector<std::tuple<int, int, ll>>& es,\n           const std::vector<int>&\
    \ ss, F f) {\n    // \u66F4\u65B0\u304C\u306A\u304F\u306A\u308B\u307E\u3067\u5168\
    \u8FBA\u3092\u7DE9\u548C\u3059\u308B\n    std::vector<ll> dist(n, INF);\n    for\
    \ (int s : ss) dist[s] = 0;\n    for (bool updated = true; updated;) {\n     \
    \   updated = false;\n        for (auto [u, v, w] : es) {\n            if (dist[u]\
    \ == INF) continue;\n            ll nd = f(dist[u], v, w);\n            if (nd\
    \ < dist[v]) {\n                dist[v] = nd;\n                updated = true;\n\
    \            }\n        }\n    }\n    for (int v = 0; v < n; v++) {\n        assert(g.dist(v)\
    \ == dist[v]);\n        assert(g.reachable(v) == (dist[v] != INF));\n        std::vector<int>\
    \ path = g.path(v);\n        if (dist[v] == INF) {\n            assert(path.empty());\n\
    \            assert(g.prev(v) == -1);\n            continue;\n        }\n    \
    \    assert(std::ranges::count(ss, path.front()) > 0);\n        assert(path.back()\
    \ == v);\n        // \u7D4C\u8DEF\u306E\u5404\u8FBA\u304C\u8DDD\u96E2\u3092\u9054\
    \u6210\u3059\u308B\n        for (int i = 0; i + 1 < int(path.size()); i++) {\n\
    \            bool ok = false;\n            for (auto [a, b, w] : es) {\n     \
    \           ok |= a == path[i] && b == path[i + 1] &&\n                      f(dist[a],\
    \ b, w) == dist[b];\n            }\n            assert(ok);\n        }\n    }\n\
    }\nvoid stress(std::mt19937& rng) {\n    const int n = 1 + rng() % 8;\n    const\
    \ int m = rng() % 20;\n    dijkstra<ll> g(n);\n    std::vector<std::tuple<int,\
    \ int, ll>> es;\n    for (int i = 0; i < m; i++) {\n        int u = rng() % n,\
    \ v = rng() % n;\n        ll w = rng() % 10;\n        g.add_edge(u, v, w);\n \
    \       es.emplace_back(u, v, w);\n    }\n    std::vector<ll> c(n);\n    for (ll&\
    \ x : c) x = rng() % 30;\n    std::vector<int> ss(rng() % 4);\n    for (int& s\
    \ : ss) s = rng() % n;\n    auto add = [](ll d, int, ll w) { return d + w; };\n\
    \    auto chmax = [&](ll d, int v, ll w) { return std::max(c[v], d + w); };\n\
    \    int s = rng() % n;\n    g.solve(s);\n    check(g, n, es, {s}, add);\n   \
    \ g.solve(ss);\n    check(g, n, es, ss, add);\n    g.solve(ss, chmax);\n    check(g,\
    \ n, es, ss, chmax);\n}\nint main() {\n    std::mt19937 rng(0);\n    for (int\
    \ i = 0; i < 10000; i++) stress(rng);\n    std::cout << \"Hello World\\n\";\n\
    }\n"
  dependsOn:
  - graph/dijkstra.hpp
  isVerificationFile: true
  path: test/unit/dijkstra.test.cpp
  requiredBy: []
  timestamp: '2026-12-31 14:46:22+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/unit/dijkstra.test.cpp
layout: document
redirect_from:
- /verify/test/unit/dijkstra.test.cpp
- /verify/test/unit/dijkstra.test.cpp.html
title: test/unit/dijkstra.test.cpp
---
