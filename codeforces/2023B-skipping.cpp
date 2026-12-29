#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

void solve(){
  int N; cin >> N;

  vector<int> a(N+1), b(N+1);
  for (int i=1; i<=N; ++i) cin >> a[i];
  for (int i=1; i<=N; ++i) cin >> b[i];
  a[0] = 0;

  vector<int> dist(N+1, INF);
  dist[1] = 0;

  priority_queue<pi, vector<pi>, greater<pi> > pq;
  pq.push(pi(0, 1));

  while (!pq.empty()){
    int v = pq.top().second, d = pq.top().first;
    pq.pop();

    if (dist[v] < d) continue;

    int u = b[v], w = a[v];
    if (dist[u] > dist[v] + w){
      dist[u] = dist[v] + w;
      pq.push(pi(dist[v] + w, u));
    }

    if (v > 1 && dist[v-1] > dist[v]){
      dist[v-1] = dist[v];
      pq.push(pi(dist[v], v-1));
    }
  }

  vector<int> prefSum(N+1); prefSum[0] = 0;
  for (int i=1; i<=N; ++i) prefSum[i] = prefSum[i-1] + a[i];

  int res = 0;
  for (int i=1; i<=N; ++i){
    res = max(res, prefSum[i] - dist[i]);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}