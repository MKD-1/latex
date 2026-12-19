/**
 * Author: Benjamin Qi, Oleksandr Kulkov, chilli
 * Date: 2020-01-12
 * License: CC0
 * Source: https://codeforces.com/blog/entry/53170, https://github.com/bqi343/USACO/blob/master/Implementations/content/graphs%20(12)/Trees%20(10)/HLD%20(10.3).h
 * enDescription: Decomposes a tree into vertex disjoint heavy paths and light
 * edges such that the path from any leaf to the root contains at most log(n)
 * light edges. Code does additive modifications and max queries, but can
 * support commutative segtree modifications/queries on paths and subtrees.
 * Takes as input the full adjacency list. VALS\_EDGES being true means that
 * values are stored in the edges, as opposed to the nodes. All values
 * initialized to the segtree default. Root must be 0.
 * Description: 将一棵树分解为顶点不相交的重路径和轻边，
 * 使得从任意叶子到根的路径最多包含 log(n) 条轻边。
 * 代码执行加法修改和最大查询，但可以支持路径和子树上的可交换线段树修改/查询。
 * 输入完整的邻接表。VALS\_EDGES 为 true 表示值存储在边上，而不是节点上。
 * 所有值初始化为线段树默认值。根默认为1。
 * Time: O((\log N)^2)
 * Status: stress-tested against old HLD
 */
#pragma once

#include "../data-structures/LazySegmentTreeNew.h"

template <bool VALS_EDGES> struct HLD {
  int N, tim = 1; // tim = 0/1
  vector<vi> adj;
  vi par, siz, rt, pos;
  Seg<Info, Tag> tree;
  HLD(vector<vi> adj_, int root = 1)
    : N(sz(adj_)), adj(adj_), par(N, -1), siz(N, 1),
      rt(N),pos(N),tree(vector<Info>(N)){
    rt[root] = root; dfsSz(root); dfsHld(root);
    // base[pos[i]]=Info{a[i]};tree=Seg<Info,Tag>(base);
  }
  void dfsSz(int u) {
    for (int& v : adj[u]) {
      adj[v].erase(find(all(adj[v]), u));
      par[v] = u;
      dfsSz(v);
      siz[u] += siz[v];
      if (siz[v] > siz[adj[u][0]]) swap(v, adj[u][0]);
    }
  }
  void dfsHld(int u) {
    pos[u] = tim++;
    for (int v : adj[u]) {
      rt[v] = (v == adj[u][0] ? rt[u] : v);
      dfsHld(v);
    }
  }
  template <class B> void process(int u, int v, B op) {
    for (;; v = par[rt[v]]) {
      if (pos[u] > pos[v]) swap(u, v);
      if (rt[u] == rt[v]) break;
      op(pos[rt[v]], pos[v] + 1);
    }
    op(pos[u] + VALS_EDGES, pos[v] + 1);
  }
  void modifyPath(int u, int v, int val) {
    process(u,v,[&](int l,int r){
      tree.update(0,N,l,r,1,{val});
    });
  }
  int queryPath(int u, int v) { // Modify depending on problem
    ll res = -1e9;
    process(u, v, [&](int l, int r) {
        res = max(res, tree.query(0, N, l, r, 1).val);
    });
    return res;
  }
  int querySubtree(int u) { // modifySubtree is similar
    return 
      tree.query(0,N,pos[u]+VALS_EDGES,pos[u]+siz[u],1).val;
  }
};
