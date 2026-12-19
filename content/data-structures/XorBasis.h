/**
 * Author: 未确认（参考文件未署名；bqi343/cp-notebook）
 * Date: 2026-11-11
 * License: CC0 1.0 (reference repository LICENSE)
 * Source: https://github.com/bqi343/cp-notebook/blob/master/Implementations/content/numerical/Matrix\%20(11.3)/XorBasis.h
 * enDescription: Unsigned 64-bit subset XOR basis; empty subset allowed.
 * add(x) returns whether rank increases. red(x) minimizes x XOR a subset XOR;
 * zero means representable. Convert negatives explicitly to unsigned;
 * comparisons use unsigned bit patterns. Initially empty; sz(b) is the rank.
 * Only read b or reset with b.clear(). Vectors decrease with distinct highest
 * bits, not reduced row echelon form; XORing all need not give the maximum.
 * No indices, intervals, deletion or subset reconstruction.
 * Description: 无符号 64 位子集异或基，允许空集。
 * add(x) 返回秩是否增加；red(x) 最小化 x 与子集异或和的异或值，零表示可表示。
 * 负数须显式转无符号，按无符号位模式比较。初始为空；sz(b) 为秩。
 * 仅可读 b 或用 b.clear() 重置。基向量递减、最高位互异，非行最简形；
 * 全部异或未必为最大值。无下标、区间、删除或方案还原。
 * Time: add, red(uce): $O(r)$; reset: $O(r)$; space: $O(r)$, $r \le 64$.
 * Status: Stress-tested against subset enumeration; sample and boundaries tested.
 */
#pragma once

struct XorBasis {
	using ull = unsigned long long;
	vector<ull> b; // Distinct highest set bits, decreasing order.
	ull red(ull x) const {
		for (ull t : b) x = min(x, x ^ t);
		return x;
	}
	bool add(ull x) {
		if (!(x = red(x))) return false;
		b.insert(lower_bound(all(b), x, greater<ull>()), x);
		return true;
	}
};
