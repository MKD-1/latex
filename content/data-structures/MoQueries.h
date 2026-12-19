/**
 * Author: Simon Lindholm
 * Date: 2019-12-28
 * License: CC0
 * Source: https://github.com/hoke-t/tamu-kactl/blob/master/content/data-structures/MoQueries.h
 * enDescription: Answer interval or tree path queries by finding an approximate TSP through the queries,
 * and moving from one query to the next by adding/removing points at the ends.
 * If values are on tree edges, change \texttt{step} to add/remove the edge $(a, c)$ and remove the initial \texttt{add} call (but keep \texttt{in}).
 * Description: 区间或树上路径询问，
 * 通过寻找一条遍历所有询问的近似旅行商问题（TSP）路线，
 * 并在两端添加/删除点从一个询问移动到下一个询问。
 * 如果值在树边上，则将 \texttt{step} 更改为添加/删除边 $(a, c)$ 
 * 并删除初始的 \texttt{add}(但保留 \texttt{in})。
 * Usage: \texttt{mo(Q)} or \texttt{moTree(Q, ed, root)}
 * Time: O(N \sqrt Q)
 * Status: stress-tested
 */
#pragma once

// f(x, cnt[x]) = 值为 x 的元素对答案的贡献，cnt[x]为 x 的元素个数
// void add(int ind, int end) {
//   int x = a[ind];
//   ans -= f(x, cnt[x]);
//   ans += f(x, ++cnt[x]);
// }
// void del(int ind, int end) {
//   int x = a[ind];
//   ans -= f(x, cnt[x]);
//   ans += f(x, --cnt[x]);
// }
void add(int ind, int end) { ... } // add a[ind] (end = 0 or 1)
void del(int ind, int end) { ... } // remove a[ind]
int calc() { ... } // compute current answer

vi mo(vector<pii> Q) {
	int L = 0, R = 0, blk = 350; // ~N/sqrt(Q)
	//max((int)(n/sqrt(max(q,1))),1); //~N*sqrt(F_R)/sqrt(Q*F_L)
	vi s(sz(Q)), res = s;
#define K(x) pii(x.first/blk, x.second ^ -(x.first/blk & 1))
	iota(all(s), 0);
	sort(all(s), [&](int i, int j){ return K(Q[i]) < K(Q[j]); });
	for (int qi : s) {
		pii q = Q[qi];
		while (L > q.first) add(--L, 0);
		while (R < q.second) add(R++, 1);
		while (L < q.first) del(L++, 0);
		while (R > q.second) del(--R, 1);
		res[qi] = calc();
	}
	return res;
}

vi moTree(vector<array<int, 2>> Q, vector<vi>& ed, int rt = 1){
  int N = sz(ed), pos[2] = {rt, rt}, blk = 350; //~N/sqrt(Q)
  vi s(sz(Q)), res = s, I(N), L(N), R(N), in(N), par(N);
  add(rt, 0), in[rt] = 1;
  auto dfs = [&](int u, int p, int dep, auto& f) -> void {
    par[u] = p;
    L[u] = N;
    if (dep) I[u] = N++;
    for (int v : ed[u]) if (v != p) f(v, u, !dep, f);
    if (!dep) I[u] = N++;
    R[u] = N;
  };
  dfs(rt, -1, 0, dfs);
#define K(x) pii(I[x[0]] / blk, I[x[1]] ^ -(I[x[0]] / blk & 1))
  iota(all(s), 0);
  sort(all(s), [&](int i, int j){ return K(Q[i]) < K(Q[j]); });
  for (int qi : s) rep(end,0,2) {
    int &a = pos[end], b = Q[qi][end], i = 0;
#define step(c) { if (in[c]) { del(a, end); in[a] = 0; } \
                  else { add(c, end); in[c] = 1; } a = c; }
    while (!(L[b] <= L[a] && R[a] <= R[b]))
      I[i++] = b, b = par[b];
    while (a != b) step(par[a]);
    while (i--) step(I[i]);
    if (end) res[qi] = calc();
  }
  return res;
}
