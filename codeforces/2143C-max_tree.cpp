#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve() {
  int N; cin >> N;

  vector<vector<int> > G(N+1);
  vector<int> indeg(N+1, 0);

  for (int i=0; i<N-1; ++i) {
    int u, v, x, y; cin >> u >> v >> x >> y;

    if (x <= y) {
      G[u].push_back(v);
      indeg[v]++;
    } else {
      G[v].push_back(u);
      indeg[u]++;
    }
  }

  queue<int> q;
  for (int i=1; i<=N; i++) {
    if (indeg[i] == 0) q.push(i);
  }

  vector<int> topo;
  while (!q.empty()) {
    int u = q.front(); q.pop();
    topo.push_back(u);

    for (auto v : G[u]) {
      indeg[v]--;
      if (indeg[v] == 0) q.push(v);
    }
  }

  vector<int> res(N+1, 0);
  for (int i=0; i<N; i++) {
    res[topo[i]] = i+1;
  }

  for (int i=1; i<=N; i++) {
    cout << res[i] << ' ';
  }
  cout << '\n';
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
