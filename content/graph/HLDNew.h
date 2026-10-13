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
 * 	使得从任意叶子到根的路径最多包含 log(n) 条轻边。
 * 	代码执行加法修改和最大查询，但可以支持路径和子树上的可交换线段树修改/查询。
 * 	输入完整的邻接表。
 * 	VALS_EDGES 为 true 表示值存储在边上，而不是节点上。
 * 	所有值初始化为线段树默认值。根默认为1。
 * Time: O((\log N)^2)
 * Status: stress-tested against old HLD
 */
#pragma once

#include "../data-structures/LazySegmentTreeNew.h"

template <bool VALS_EDGES> struct HLD {
	int N, tim = 0;
	vector<vi> adj;
	vi par, siz, rt, pos;
	Seg<Info, Tag> tree;
	HLD(vector<vi> adj_, int root = 1)
		: N(sz(adj_)), adj(adj_), par(N, -1), siz(N, 1),
		  rt(N),pos(N),tree(vector<Info>(N))
			{rt[root] = root; dfsSz(root); dfsHld(root);}
	void dfsSz(int v) {
		for (int& u : adj[v]) {
			adj[u].erase(find(all(adj[u]), v));
			par[u] = v;
			dfsSz(u);
			siz[v] += siz[u];
			if (siz[u] > siz[adj[v][0]]) swap(u, adj[v][0]);
		}
	}
	void dfsHld(int v) {
		pos[v] = tim++;
		for (int u : adj[v]) {
			rt[u] = (u == adj[v][0] ? rt[v] : u);
			dfsHld(u);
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
		int res = -1e9;
		process(u, v, [&](int l, int r) {
				res = max(res, tree.query(0, N, l, r, 1).val);
		});
		return res;
	}
	int querySubtree(int v) { // modifySubtree is similar
		return 
			tree.query(0,N,pos[v]+VALS_EDGES,pos[v]+siz[v],1).val;
	}
};
