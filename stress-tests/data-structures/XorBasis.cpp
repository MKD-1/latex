#include "../utilities/template.h"

#include "../../content/data-structures/XorBasis.h"

using ull = XorBasis::ull;

// Enumerate every subset XOR independently of basis elimination.
void check(const vector<ull>& a, mt19937_64& rng) {
	XorBasis basis;
	set<ull> span{0};
	for (ull x : a) {
		bool independent = !span.count(x);
		int rank = sz(basis.b);
		assert(basis.add(x) == independent);
		assert(sz(basis.b) == rank + independent);
		vector<ull> old(all(span));
		for (ull y : old) span.insert(x ^ y);
		assert(span.size() == (size_t(1) << sz(basis.b)));
		assert(is_sorted(all(basis.b), greater<ull>()));
		for (ull y : span) assert(basis.red(y) == 0);
		ull query = rng(), expected = ULLONG_MAX;
		for (ull y : span) expected = min(expected, query ^ y);
		assert(basis.red(query) == expected);
	}
	const XorBasis& cb = basis;
	vector<ull> saved = cb.b;
	vector<ull> queries{0, 1, 1ULL << 63, ULLONG_MAX};
	if (all_of(all(a), [](ull x) { return x < 256; })) {
		rep(x,0,256) queries.push_back((ull)x);
	}
	rep(i,0,20) queries.push_back(rng());
	for (ull x : queries) {
		ull expected = ULLONG_MAX;
		for (ull y : span) expected = min(expected, x ^ y);
		assert(cb.red(x) == expected);
	}
	assert(cb.b == saved);
	vector<ull> shuffled = a;
	shuffle(all(shuffled), rng);
	XorBasis other;
	for (ull x : shuffled) other.add(x);
	assert(sz(other.b) == sz(basis.b));
	for (ull x : queries) assert(other.red(x) == cb.red(x));
}

int main() {
	mt19937_64 rng(20261111);
	XorBasis sample;
	assert(sample.add(1));
	assert(sample.add(2));
	assert(!sample.add(3));
	assert(sample.add(7));
	assert(!sample.add(4));
	assert(sample.red(6) == 0);
	assert(sample.red(8) == 8);
	assert(sz(sample.b) == 3);
	cout << "Reference sample passed!" << endl;

	check({}, rng);
	check({0}, rng);
	check({0, 0, 0}, rng);
	check({7, 7, 7}, rng);
	check({1, 2, 3, 7, 4}, rng);
	check({1ULL << 63, ULLONG_MAX, (1ULL << 63) - 1}, rng);
	check({static_cast<ull>(-1LL), static_cast<ull>(LLONG_MIN),
		static_cast<ull>(LLONG_MAX)}, rng);

	XorBasis full;
	rep(i,0,64) assert(full.add(1ULL << i));
	assert(sz(full.b) == 64);
	assert(!full.add(ULLONG_MAX));
	rep(i,0,1000) assert(full.red(rng()) == 0);
	full.b.clear();
	assert(full.b.empty() && full.red(ULLONG_MAX) == ULLONG_MAX);
	assert(!full.add(0));
	assert(full.add(ULLONG_MAX));
	assert(full.red(ULLONG_MAX) == 0);
	cout << "Boundary tests passed!" << endl;

	rep(it,0,4000) {
		int n = (int)(rng() % 13);
		vector<ull> a(n);
		rep(i,0,n) {
			a[i] = it % 2 ? rng() : rng() % 256;
			if (i && rng() % 4 == 0) a[i] = a[i - 1];
		}
		check(a, rng);
	}
	cout << "4000 random subset-enumeration tests passed!" << endl;
}
