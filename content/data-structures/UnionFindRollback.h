/**
 * Author: Lukas Polacek, Simon Lindholm
 * Date: 2019-12-26
 * License: CC0
 * Source: folklore
 * enDescription: Disjoint-set data structure with undo.
 * If undo is not needed, skip st, time() and rollback().
 * Description: 支持撤销操作的并查集数据结构。
 * 如果不需要撤销，可以省去 st、time() 和 rollback()
 * Usage: int t = uf.time(); ...; uf.rollback(t);
 * Time: $O(\log(N))$
 * Status: tested as part of DirectedMST.h
 */
#pragma once

struct RollbackUF {
  vi p; vector<pii> st;
  RollbackUF(int n) : p(n, -1) {}
  int size(int x) { return -p[find(x)]; }
  int find(int x) { return p[x] < 0 ? x : find(p[x]); }
  int time() { return sz(st); }
  void rollback(int t) {
	  for (int i = time(); i-- > t;)
      p[st[i].first] = st[i].second;
    st.resize(t);
  }
  bool merge(int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return false;
    if (p[a] > p[b]) swap(a, b);
    st.push_back({a, p[a]});
    st.push_back({b, p[b]});
    p[a] += p[b]; p[b] = a;
    return true;
  }
};
