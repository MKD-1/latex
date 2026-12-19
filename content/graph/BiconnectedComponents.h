/**
 * Author: Simon Lindholm
 * Date: 2017-04-17
 * License: CC0
 * Source: folklore
 * enDescription: Finds all biconnected components in an undirected graph, and
 *  runs a callback for the edges in each. In a biconnected component there
 *  are at least two internally disjoint paths between any two nodes (a cycle
 *  exists through them). Note that a node can be in several components. An
 *  edge which is not in a component is a bridge, i.e., not part of any cycle.
 * Description: 求无向图的所有双连通分量，并对每个分量中的边运行回调函数。
 * 	在一个双连通分量中，任意两个节点之间至少有两条内部不相交的路径（存在一条通过它们的环）。
 * 	注意，一个节点可以属于多个分量。未包含在任何分量中的边是桥，即不属于任何环。
 * Usage:
 *  int eid = 0; ed.resize(N);
 *  for each edge (a,b) {
 *    ed[a].emplace_back(b, eid);
 *    ed[b].emplace_back(a, eid++); }
 *  bicomps([\&](const vi\& edgelist) {...});
 * Time: O(E + V)
 * Status: tested during MIPT ICPC Workshop 2017
 */
#pragma once

vi val, z; // 注意自环
vector<vector<pii>> ed;
int Time;
template<class F>
int dfs(int u, int par, F& f) {
  int me = val[u] = ++Time, low = me;
  for (auto [v, e] : ed[u]) if (e != par) {
    if (val[v]) { // 非树边
      low = min(low, val[v]);
      if (val[v] < me) // 返祖边
        z.push_back(e);
    } else {
      int si = sz(z);
      int vlow = dfs(v, e, f);
      low = min(low, vlow);
      if (vlow == me) {
        z.push_back(e);
        f(vi(z.begin() + si, z.end()));
        z.resize(si);
      }
      else if (vlow < me) z.push_back(e);
      else { /* e is a bridge */ } // 边双,找桥,删桥,求连通分量
    }
  }
  return low;
}

template<class F>
void bicomps(F f) {
  val.assign(sz(ed), 0);
	Time = 0;
  rep(i,1,sz(ed)) if (!val[i]) dfs(i, -1, f); // 0/1-index
}
