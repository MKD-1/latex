/**
 * Author: 未确认
 * Date: 2026-11-11
 * License: 未确认
 * Source: 用户提供《线性代数与优化(1)》，“异或线性基 / 基本操作”
 * enDescription: Subset XOR basis with labels and order statistics, including
 * the empty subset. Values must be below 2^(mxb+1); set mxb in [0,62].
 * insert returns (independent, reduced label), XORing labels during elimination.
 * kth(k) is zero-based over distinct XORs, or -1 out of range; count_less(x)
 * counts distinct XORs strictly below unsigned x. Neither query changes base.
 * Initially empty; reset with basis = {}. No indices or interval operations.
 * Description: 带方案标签及顺序统计的子集异或基，包含空集。
 * 输入须小于 $2^{mxb+1}$，mxb 可设为 [0,62]，不接受负数。
 * insert 返回（是否独立，消元后标签），消元时同步异或标签。
 * kth(k) 按不同异或值从零编号，越界返回 -1；count\_less(x) 统计严格小于
 * 无符号 x 的不同异或值数。查询不修改 base；初始为空，用 basis = \{\} 重置。
 * 无下标或区间操作；元素数及子集方案重数由调用者维护。
 * Usage: // r = rank; id stores chosen input indices.
 * auto [ok, mask] = basis.insert(x, 1ULL << r);
 * // Success: id.push_back(index); ++r;
 * // Failure: mask ^= 1ULL << r;
 * // Set bits select id entries representing x.
 * Time: Each operation $O(B)$; space $O(B)$, $B=mxb+1$.
 * Status: Stress-tested against subset enumeration; samples and boundaries tested.
 */
#pragma once

struct XorBasisFull {
	using ull = unsigned long long;
	static constexpr int mxb = 40; // May be changed to 0..62.
	array<pair<ull, ull>, mxb + 1> base{};
	pair<bool, ull> insert(ull x, ull mask = 0) {
		for (int i = mxb; i >= 0 && x; --i) {
			if (!(x >> i & 1)) continue;
			auto& [b, m] = base[i];
			if (!b) {
				b = x, m = mask;
				return {true, mask};
			}
			x ^= b, mask ^= m;
		}
		return {false, mask};
	}
	ll kth(ull k) const {
		int r = 0;
		for (auto [b, m] : base) r += b != 0;
		if (k >= (1ULL << r)) return -1;
		ull res = 0;
		for (int i = mxb; i >= 0; --i) {
			ull b = base[i].first;
			if (!b) continue;
			--r;
			if (((res >> i) ^ (k >> r)) & 1) res ^= b;
		}
		return (ll)res;
	}
	ull count_less(ull x) const {
		int r = 0;
		for (auto [b, m] : base) r += b != 0;
		if (x >> (mxb + 1)) return 1ULL << r;
		ull cur = 0, res = 0;
		for (int i = mxb; i >= 0; --i) {
			ull b = base[i].first;
			bool xb = x >> i & 1, cb = cur >> i & 1;
			if (b) {
				--r;
				if (xb) res += 1ULL << r;
				if (cb != xb) cur ^= b;
			} else if (cb != xb) {
				if (xb) res += 1ULL << r;
				return res;
			}
		}
		return res;
	}
};
