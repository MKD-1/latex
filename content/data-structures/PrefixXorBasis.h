/**
 * Author: 未确认
 * Date: 2026-11-11
 * License: 未确认
 * Source: 用户提供《线性代数与优化(1)》，“前缀线性基”
 * enDescription: Timestamped subset XOR basis; positions start at 1.
 * Insert nonnegative x below 2^(mxb+1), with increasing positive positions.
 * Set mxb in [0,63]. In the snapshot after r, vectors with timestamp >= l
 * span exactly [l,r]. red(l,x) minimizes x XOR a subset XOR (zero means
 * representable); max_xor(l,x) maximizes it. Both allow the empty subset.
 * Queries accept any unsigned 64-bit x and do not modify base.
 * Initially empty; reset with basis = {}. Only insert may change base.
 * Description: 带时间戳的子集异或基，下标从 1 开始。
 * 按递增正下标插入非负数，值须小于 $2^{mxb+1}$，mxb 可设为 [0,63]。
 * 第 r 个前缀快照中，时间戳不小于 l 的向量恰好张成闭区间 [l,r]。
 * red(l,x) 最小化 x 与子集异或和的异或值，零表示可表示；
 * max\_xor(l,x) 最大化该值，均允许空集。查询 x 可为任意无符号 64 位数，
 * 查询不修改 base；初始为空，用 basis = \{\} 重置，仅 insert 可修改 base。
 * Usage: vector<PrefixXorBasis> pb(n + 1);
 * rep(i,1,n+1) { pb[i] = pb[i-1]; pb[i].insert(a[i], i); }
 * auto ans = pb[r].max_xor(l); // 1 <= l <= r <= n
 * Time: Insert/query $O(B)$; all snapshots $O(nB)$ total.
 * Memory: $O(B)$ per snapshot, $B=mxb+1$.
 * Status: Stress-tested against interval subset enumeration.
 */
#pragma once

struct PrefixXorBasis {
	using ull = unsigned long long;
	static constexpr int mxb = 20; // May be changed to 0..63.
	array<pair<ull, int>, mxb + 1> base{};
	void insert(ull x, int np) {
		for (int i = mxb; i >= 0 && x; --i) {
			if (!(x >> i & 1)) continue;
			auto& [b, p] = base[i];
			if (p < np) swap(b, x), swap(p, np);
			x ^= b;
		}
	}
	ull red(int l, ull x) const {
		for (int i = mxb; i >= 0; --i) {
			auto [b, p] = base[i];
			if (p >= l) x = min(x, x ^ b);
		}
		return x;
	}
	ull max_xor(int l, ull x = 0) const {
		for (int i = mxb; i >= 0; --i) {
			auto [b, p] = base[i];
			if (p >= l) x = max(x, x ^ b);
		}
		return x;
	}
};
