#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

#define pi pair<int,int>

void dfs(int i, int p, int & t, const int N, vector<vector<pi> > & G, vector<int> & bridges, vector<int> & disc, vector<int> & low){
	if (disc[i] != -1){
		return;
	}

	low[i] = disc[i] = t++;

	for (auto [j, ix] : G[i]){
		if (j == p) continue;

		int prev = disc[N];
		dfs(j, i, t, N, G, bridges, disc, low);

		if (low[j] > disc[i] && prev != disc[N]){
			bridges.push_back(ix);
		}

		low[i] = min(low[i], low[j]);
	}
}

void solve(){
	int N, M; cin >> N >> M;

	vector<vector<pi> > G(N+1);
	vector<pi> edges;
	for (int i=0; i<M; ++i){
		int u, v; cin >> u >> v;
		edges.push_back(pi(u,v));

		G[u].push_back(pi(v,i));
		G[v].push_back(pi(u, i));
	}

	vector<int> bridges, disc(N+1,-1), low(N+1,-1);
	int t=1;
	dfs(1, 1, t, N, G, bridges, disc, low);
	sort(bridges.begin(), bridges.end());

	vector<int> nearest(N+1, -1);
	queue<int> q;
	for (int ix : bridges){
		int a = edges[ix].first, b = edges[ix].second;

		if (nearest[a] == -1){
			nearest[a] = ix+1;
			q.push(a);
		}
		if (nearest[b] == -1){
			nearest[b] = ix+1;
			q.push(b);
		}
	}

	while (!q.empty()){
		int u = q.front(); q.pop();

		for (auto [v, ix] : G[u]){
			if (nearest[v] == -1){
				nearest[v] = nearest[u];
				q.push(v);
			}
		}
	}

	int Q; cin >> Q;
	while (Q--){
		int c; cin >> c;
		cout << nearest[c] << ' ';
	}
	cout << '\n';
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int T; cin >> T;
	while (T--) solve();
	return 0;
}