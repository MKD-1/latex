/**
 * Author: Simon Lindholm, chilli
 * Date: 2018-07-23
 * License: CC0
 * Source: http://codeforces.com/blog/entry/60737
 * Description: Hash map with mostly the same API as unordered\_map, but \tilde
 * 3x faster. Uses 1.5x memory.
 * Initial capacity must be a power of 2 (if provided).
 */
#pragma once

/**
 * gp_hash_table 最大负载因子的确定方法
 *
 * 设 N 为最多同时存在的不同键的数量
 *    B = 2^k 为目标哈希表容量
 *    S 为每个槽位占用的字节数
 *    M 为扣除其他内存开销后的可用内存（MB）
 *
 * 1. 确定容量 B
 *    默认每次扩容容量翻倍，扩容时新旧空间同时存在。
 *    正常内存 = B * S / 1e6 MB
 *    峰值内存 = 1.5 * B * S / 1e6 MB
 *    选取满足下式的最大 2 的幂次 B：
 *        1.5 * B * S / 1e6 < M
 *
 * 2. 确定最大负载因子 alpha
 *    为避免扩容至 2B，需要满足：
 *        alpha > N / B
 *    实际取值应适当留出余量。
 *    默认值为 0.5，内存紧张时可考虑 0.7、0.75、0.8。
 *    负载因子过高会增加哈希冲突后的探测开销。
 *
 * 3. 示例（Subsegment Inversion）
 *    N <= 6e6，内存限制 512 MB
 *    本地 GCC 15.2 下 <ll,int> 每个槽位占 24 B
 *    B = 2^23，峰值内存约 301.99 MB
 *    B = 2^24，峰值内存约 603.98 MB（MLE）
 *    alpha > 6e6 / 2^23 = 0.7153
 *    因此取 alpha = 0.75。
 *
 * 4. 构造参数
 *    {{1 << 16}, {0.125f, MAX_LOAD}}
 *    1 << 16 : 初始容量
 *    0.125f  : 最小负载因子（缩容）
 *    MAX_LOAD : 最大负载因子（扩容）
 *
 * 注意：槽位大小受数据类型、内存对齐和编译环境影响。
 */

#include <bits/extc++.h> /** keep-include */
// To use most bits rather than just the lowest ones:
struct chash { // large odd number for C
	const uint64_t C = ll(4e18 * acos(0)) | 71;
	ll operator()(ll x) const { return __builtin_bswap64(x*C); }
};
__gnu_pbds::gp_hash_table<ll,int,chash> h({},{},{},{},{1<<16});

// For CodeForces, or other places where hacking might be a problem:

const int RANDOM = chrono::high_resolution_clock::now().time_since_epoch().count();
struct chash { // To use most bits rather than just the lowest ones:
	const uint64_t C = ll(4e18 * acos(0)) | 71; // large odd number
	ll operator()(ll x) const { return __builtin_bswap64((x^RANDOM)*C); }
};
__gnu_pbds::gp_hash_table<ll, int, chash> h({},{},{},{}, {1 << 16});

__gnu_pbds::gp_hash_table<ll, int, chash> h({},{},{},{},
	 {1 << 16},{0.125f,0.75f});//min load factor, max load factor

