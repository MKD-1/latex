/**
 * Author: Lukas Polacek
 * Date: 2009-10-28
 * License: CC0
 * Source: Czech graph algorithms book, by Demel. (Tarjan's algorithm)
 * enDescription: Finds strongly connected components in a
 * directed graph. If vertices $u, v$ belong to the same component,
 * we can reach $u$ from $v$ and vice versa.
 * Description: 在有向图中寻找强连通分量。如果顶点 $u, v$ 属于同一个分量，则可以从 $v$ 到达 $u$，反之亦然。
 * Usage: scc(graph, [\&](vi\& v) { ... }) visits all components
 * in reverse topological order. comp[i] holds the component
 * index of a node (a component only has edges to components with
 * lower index). ncomps will contain the number of components.
 * Time: O(E + V)
 * Status: Bruteforce-tested for N <= 5
 */
#pragma once

vi val, comp, z, cont;
int Time, ncomps;
template<class G, class F> int dfs(int u, G& g, F& f) {
  int low = val[u] = ++Time, x; z.push_back(u);
  for (auto v : g[u]) if (comp[v] < 0)
    low = min(low, val[v] ?: dfs(v,g,f));

  if (low == val[u]) {
    do {
      x = z.back(); z.pop_back();
      comp[x] = ncomps;
      cont.push_back(x);
    } while (x != u);
    f(cont); cont.clear();
    ncomps++;
  }
  return val[u] = low;
}
template<class G, class F> void scc(G& g, F f) {
  int n = sz(g);
  val.assign(n, 0); comp.assign(n, -1);
  Time = ncomps = 0;
  rep(i,1,n) if (comp[i] < 0) dfs(i, g, f); // 0/1-index
}
