uint64_t seed = chrono::steady_clock::now()
	.time_since_epoch().count() ^ random_device{}();
mt19937 rng(seed);
template<class T> // [l, r]
T randi(T l,T r){return uniform_int_distribution<T>(l,r)(rng);}
vi randvi(int n, int l, int r) {
	vi v(n);
	rep(i, 0, sz(v))v[i] = randi(l, r);
	return v;
}
vi randp(int n) {
	vi p(n);
	iota(all(p), 1);
	shuffle(all(p), rng);
	return p;
}
vector<pii> pruferCodeToTree(const vi &pru) {
  int len = sz(pru), n = len + 2;
  vi deg(n + 1, 1), par(n + 1, 0);
  for (int f: pru)deg[f]++;
  int p = 1, leaf = p;
  for (; deg[p] != 1; leaf = ++p);
  for (int f: pru) {
    par[leaf] = f;
    if (--deg[f] == 1 && f < p)leaf = f;
    else
      for (p++; deg[p] != 1; leaf = ++p);
  }
  par[leaf] = n;
  vector<pii> ed;
  rep(i, 1, n+1) if (par[i])
    ed.push_back({i, par[i]});
  return ed;
}
vector<pii> genRandomTree(int n) {
  vi pfc;
  rep(i, 0, n-2)
    pfc.push_back(rand() % (n - 1) + 1);
  auto ed = pruferCodeToTree(pfc);
  // for (auto &p: ed)p.first--, p.second--;
  return ed;
}
int main(int argc, char *argv[]) {
	if (argc >= 2)
		seed = stoull(argv[1]), rng.seed(seed);
	cerr << seed << endl;
	return 0;
}
