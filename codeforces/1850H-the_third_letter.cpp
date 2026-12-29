#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

bool dfs(int u, int dist, vector<vector<pi> > & G, vector<int> & pos){
  if (pos[u] != INF){
    return pos[u] == dist;
  }
  pos[u] = dist;

  bool res = true;
  for (pi par : G[u]){
    int v = par.first, w = par.second;

    res &= dfs(v, dist + w, G, pos);
  }

  return res;
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<pi> > G(N+1);
  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;

    G[u].push_back(pi(v,w));
    G[v].push_back(pi(u,-w));
  }

  vector<int> pos(N+1,INF); 
  bool res = true;
  for (int i=1; i<=N && res; ++i){
    if (pos[i] == INF){
      res &= dfs(i, 0, G, pos);
    }
  }

  cout << (res ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}