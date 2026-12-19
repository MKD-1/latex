#include "../utilities/template.h"

#include "../../content/various/MedianOfMedians.h"

void check(const vi& a, int l, int r) {
	vi ref = a;
	sort(ref.begin() + l, ref.begin() + r);
	rep(k,l,r) {
		vi b = a;
		int x = l == 0 && r == sz(a) ? bfprt(b, k) : bfprt(b, k, l, r);
		assert(x == ref[k] && b[k] == x);
		rep(i,l,k) assert(b[i] <= x);
		rep(i,k+1,r) assert(b[i] >= x);
		sort(b.begin() + l, b.begin() + r);
		assert(b == ref);
	}
}

int main() {
	check({-1}, 0, 1);
	check(vi(37, 7), 0, 37);
	check({1, INT_MAX, -2, 0, INT_MIN, 0, INT_MAX, -3, 2}, 1, 8);
	vi v(127);
	iota(all(v), -63);
	check(v, 0, sz(v));
	reverse(all(v));
	check(v, 3, sz(v)-2);
	rep(it,0,3000) {
		int n = rand() % 80 + 1;
		vi a(n);
		for (int& x : a) x = it % 2 ? rand() % 7 - 3 : rand() - RAND_MAX/2;
		check(a, 0, n);
		int l = rand() % n;
		check(a, l, l + 1 + rand() % (n-l));
	}
	cout << "Tests passed!" << endl;
}
