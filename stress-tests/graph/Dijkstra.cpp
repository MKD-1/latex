#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/Dijkstra.h"

vector<ll> bellmanFord(vector<vector<Ed>>& adj, int s) {
	vector<ll> dist(sz(adj), infl);
	if (adj.empty()) return dist;
	dist[s] = 0;
	rep(_,0,sz(adj)-1) for (int u = 0; u < sz(adj); u++)
		if (dist[u] != infl) for (auto [v, w] : adj[u])
			dist[v] = min(dist[v], dist[u] + w);
	return dist;
}

int main() {
	vector<vector<Ed>> empty;
	assert(dijkstra(empty, 0).empty());

	vector<vector<Ed>> fixed(4);
	fixed[0] = {{1, 5}, {1, 0}, {2, 4}};
	fixed[1] = {{2, 0}, {1, 0}};
	assert((dijkstra(fixed, 0) == vector<ll>{0, 0, 0, infl}));

	vector<vector<Ed>> large(3);
	large[0] = {{1, 1LL << 60}, {2, (1LL << 60) + 2}};
	large[1] = {{2, 1}};
	assert((dijkstra(large, 0) == vector<ll>{0, 1LL << 60, (1LL << 60) + 1}));

	rep(it,0,10000) {
		int n = rand() % 10 + 1;
		vector<vector<Ed>> adj(n);
		rep(_,0,rand() % 40) {
			int u = rand() % n, v = rand() % n;
			adj[u].push_back({v, rand() % 30});
		}
		int s = rand() % n;
		assert(dijkstra(adj, s) == bellmanFord(adj, s));
	}
	cout << "Tests passed!" << endl;
}
