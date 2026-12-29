#include <iostream>
#include <vector>
#include <queue>
 
using namespace std;
 
#define int long long
 
#define pi pair<int,int>
#define pii pair<pi, int>
 
const int INF = 3e18;
 
void solve(){
  int N, M; cin >> N >> M;
 
  vector<vector<pi> > Grafo(N+1);
  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;
    Grafo[u].push_back(pi(v,w));
    Grafo[v].push_back(pi(u,w));
  }
 
  priority_queue<pii, vector<pii>, greater<pii> > pq; pq.push(pii(pi(0,-1), 0));
  vector<bool> visited(N+1, false); 
  vector<pi> dist(N+1, pi(INF, INF)); dist[1] = pi(0,0);
  while(!pq.empty()){
    int u = -pq.top().first.second;
    int c1 = pq.top().first.first, c2 = pq.top().second;
    pq.pop();
 
    if (dist[u] < pi(c1, c2)) continue;
    visited[u] = true;
 
    if (u == N) break;
 
    for (pi par : Grafo[u]){
      int v = par.first, w = par.second;

      pi newPar = pi(c1 + (u < v), c2 + w);
 
      if (dist[v] > newPar){
        dist[v] = newPar;
        pq.push(pii(pi(c1 + (u < v), -v), c2 + w));
      }
    }
  }
 
  cout << dist[N].first << ' ' << dist[N].second << '\n';
}
 
signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
 
  int T; cin >> T;
  while(T--) solve();
  return 0;
}