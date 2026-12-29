#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

void DFS_bridges(int u, int p, int & node, vector<vector<int> > & Grafo, vector<int> & disc, vector<int> & low, vector<pi> & res){
  if (disc[u] != -1) return;

  disc[u] = low[u] = node++;
  for (int v : Grafo[u]){
    if (v == p) continue;
   
    if (disc[v] == -1){
      DFS_bridges(v, u, node, Grafo, disc, low, res);

      if (low[v] <= disc[u]){
        res.push_back(pi(u,v));
      }
      low[u] = min(low[u], low[v]);
    } else {
      low[u] = min(low[u], disc[v]);

      if (disc[v] < disc[u]) res.push_back(pi(u,v));
    }
  }
}

void solve(){
  int N, M, K; cin >> N >> M >> K;

  vector<vector<int> > Grafo(N);
  for (int i=0; i<M; ++i){
    int u,v; cin >> u >> v;

    Grafo[u].push_back(v);
    Grafo[v].push_back(u);
  }

  int node=0;
  vector<int> disc(N, -1), low(N);
  vector<pi> res;
  for (int i=0; i<N; ++i){
    if (disc[i] == -1){
      DFS_bridges(i, -1, node, Grafo, disc, low, res);
    }
  }

  if (res.size() < K){
    cout << "NO\n";
    return;
  }

  cout << "SI\n";
  for (int i=0; i<K; ++i){ 
    cout << res[i].first << ' ' << res[i].second << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}