#include "../utilities/template.h"

#include "../../content/data-structures/XorHash.h"

static_assert(is_same_v<decltype(xorHash), vector<ull>(int)>);

int main() {
	assert(xorHash(0).empty());
	auto one = xorHash(1);
	assert(sz(one) == 1);

	// {0, 2} -> {2} -> {} using the same table.
	auto h = xorHash(3);
	assert(sz(h) == 3);
	ull s = h[0] ^ h[2];
	s ^= h[0];
	assert(s == h[2]);
	s ^= h[2];
	assert(s == 0);

	mt19937 rng(20261215);
	ull varying = 0;
	rep(n,1,129) {
		h = xorHash(n);
		assert(sz(h) == n);
		for (ull x : h) varying |= x ^ h[0];

		// Compare incremental toggles with a fresh XOR of the set.
		set<int> active;
		ull hash = 0;
		rep(it,0,1000) {
			int i = int(rng() % n);
			hash ^= h[i];
			if (!active.erase(i)) active.insert(i);
			ull expected = 0;
			for (int j : active) expected ^= h[j];
			assert(hash == expected);
		}
	}
	assert(varying == ULLONG_MAX);
	cout << "Tests passed!\n";
}
