#include "../utilities/template.h"

#include "../../content/graph/FloydBitset.h"

int main() {
	mt19937 rng(1234567);
	for (int it = 0; it < 20000; ++it) {
		int n = rng() % 9;
		vector<bitset<16>> got(n), want(n);
		for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
			if (rng() % 4 == 0) got[i][j] = want[i][j] = true;
		for (int k = 0; k < n; ++k) want[k].set(k);
		for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i)
			if (want[i][k]) want[i] |= want[k];
		floydBitset(got);
		assert(got == want);
	}
	vector<bitset<1>> single(1);
	floydBitset(single);
	assert(single[0][0]);
	cout << "Tests passed!\n";
}
