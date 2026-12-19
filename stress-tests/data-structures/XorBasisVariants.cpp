#include "../utilities/template.h"
#include "../../content/data-structures/XorBasisFull.h"
#include "../../content/data-structures/PrefixXorBasis.h"

using ull = unsigned long long;

vector<ull> enumerate(const vector<ull>& a) {
	vector<ull> s{0};
	for (ull x : a) {
		int n = sz(s);
		rep(i,0,n) s.push_back(s[i] ^ x);
	}
	sort(all(s));
	s.erase(unique(all(s)), s.end());
	return s;
}

ull decode(const vector<ull>& a, ull mask) {
	ull res = 0;
	rep(i,0,sz(a)) if (mask >> i & 1) res ^= a[i];
	return res;
}

void fullCheck(const vector<ull>& a, mt19937_64& rng) {
	XorBasisFull basis;
	vector<ull> chosen, prefix;
	for (ull x : a) {
		auto old = enumerate(prefix);
		ull tag = 1ULL << sz(chosen);
		auto [ok, mask] = basis.insert(x, tag);
		assert(ok == !binary_search(all(old), x));
		if (ok) chosen.push_back(x);
		else assert(decode(chosen, mask ^ tag) == x);
		for (auto [b, m] : basis.base)
			assert(decode(chosen, m) == b);
		prefix.push_back(x);
		auto span = enumerate(prefix);
		rep(k,0,sz(span)) {
			assert(basis.kth((ull)k) == (ll)span[k]);
			assert(basis.count_less(span[k]) == (ull)k);
		}
		assert(basis.kth(span.size()) == -1);
	}
	auto span = enumerate(a);
	auto saved = basis.base;
	vector<ull> queries{0, 1, ULLONG_MAX, 1ULL << 63,
		1ULL << (XorBasisFull::mxb + 1)};
	rep(i,0,30) queries.push_back(rng() & ((1ULL << 41)-1));
	for (ull x : queries) {
		ull expected = (ull)(lower_bound(all(span), x) - span.begin());
		assert(basis.count_less(x) == expected);
	}
	assert(basis.kth(0) == 0);
	assert(basis.kth(ULLONG_MAX) == -1);
	assert(basis.base == saved);
	basis = {};
	assert(basis.kth(0) == 0 && basis.kth(1) == -1);
}

void prefixCheck(const vector<ull>& a, mt19937_64& rng) {
	vector<PrefixXorBasis> pb(sz(a) + 1);
	assert(pb[0].red(1, ULLONG_MAX) == ULLONG_MAX);
	assert(pb[0].max_xor(1) == 0);
	rep(r,1,sz(a)+1) {
		pb[r] = pb[r-1];
		pb[r].insert(a[r-1], r);
		auto saved = pb[r].base;
		rep(l,1,r+2) {
			vector<ull> part(a.begin()+(l-1), a.begin()+r);
			auto span = enumerate(part);
			vector<ull> q{0, ULLONG_MAX, rng()};
			for (ull x : span) {
				assert(pb[r].red(l, x) == 0);
				q.push_back(x);
			}
			for (ull x : q) {
				ull lo = ULLONG_MAX, hi = 0;
				for (ull y : span) lo = min(lo,x^y), hi = max(hi,x^y);
				assert(pb[r].red(l, x) == lo);
				assert(pb[r].max_xor(l, x) == hi);
			}
		}
		assert(pb[r].base == saved);
	}
}

int main() {
	mt19937_64 rng(20261111);
	for (vector<ull> a : {vector<ull>{}, {0}, {7,7,0}, {1,2,3,7,4}}) {
		fullCheck(a, rng);
		prefixCheck(a, rng);
	}
	fullCheck({1ULL << 40, (1ULL << 41)-1, (1ULL << 40)-1}, rng);
	prefixCheck({1ULL << 20, (1ULL << 21)-1, 0, 1ULL << 20}, rng);
	XorBasisFull full;
	rep(i,0,41) assert(full.insert(1ULL << i).first);
	ull count = 1ULL << 41;
	assert(full.kth(count-1) == (ll)(count-1));
	assert(full.kth(count) == -1);
	assert(full.count_less(count) == count);
	assert(full.count_less(ULLONG_MAX) == count);
	PrefixXorBasis pf;
	rep(i,0,21) pf.insert(1ULL << i, i+1);
	rep(l,1,23) {
		ull expected = l <= 21 ? ((1ULL << 21)-1) ^ ((1ULL << (l-1))-1) : 0;
		assert(pf.max_xor(l) == expected);
		assert(pf.red(l, ULLONG_MAX) == (ULLONG_MAX ^ expected));
	}
	pf = {};
	assert(pf.max_xor(1) == 0 && pf.red(1, 7) == 7);
	pf.insert(7, 1);
	assert(pf.max_xor(1) == 7 && pf.red(1, 7) == 0);
	rep(it,0,1500) {
		vector<ull> a((size_t)(rng() % 10));
		for (ull& x : a) x = rng() & ((1ULL << 41)-1);
		fullCheck(a, rng);
		for (ull& x : a) x &= (1ULL << 21)-1;
		prefixCheck(a, rng);
		for (ull& x : a) x %= 16;
		fullCheck(a, rng);
		prefixCheck(a, rng);
	}
	cout << "Samples, boundaries and 1500 random pairs passed!" << endl;
}
