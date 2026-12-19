/**
 * Author: OpenAI Codex
 * Date: 2026-12-15
 * License: 未确认
 * Source: 用户指定的均匀分布与打乱方式，种子写法参考 content/contest/gen.h
 * enDescription: Set XOR hashing for indices [0,n), n >= 0.
 * Each call returns n uniform keys from [0, 2^64 - 1],
 * shuffled to guard against crafted inputs. For n = 0 the
 * table is empty. Share it across sets being compared.
 * Start at zero and XOR h[i] to toggle i. Pairs cancel.
 * Distinct sets may collide.
 * Description: 集合异或哈希，元素编号为 $[0,n)$，$n \ge 0$。
 * 每次从 $[0,2^{64}-1]$ 均匀抽取 $n$ 个值，打乱后返回以应对构造数据。
 * $n=0$ 时返回空表。待比较的集合共用一张表。
 * 空集哈希为 0，增删 $i$ 均异或 $h[i]$。相同元素成对抵消，不同集合可能碰撞。
 * Usage: auto h = xorHash(3); ull s = h[0] ^ h[2];
 * Time: 生成期望 $O(n)$，单次增删 $O(1)$
 * Memory: $O(n)$
 * Status: Stress-tested against explicit sets.
 */
#pragma once

using ull = unsigned long long;
vector<ull> xorHash(int n) {
	static mt19937_64 rng(chrono::steady_clock::now()
		.time_since_epoch().count() ^ random_device{}());
	vector<ull> h(n);
	for (ull& x : h) x = uniform_int_distribution<ull>(
		0, std::numeric_limits<ull>::max())(rng);
	shuffle(all(h), rng);
	return h;
}
