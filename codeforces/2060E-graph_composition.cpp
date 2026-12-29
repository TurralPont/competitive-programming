#include <iostream>
#include <vector>

using namespace std;

#define int long long

void DFS_assign(int u, int K, vector<bool> & visited, vector<vector<int> > & Graph, vector<int> & comp){
  if (visited[u]) return;
  visited[u] = true;

  comp[u] = K;

  for (int v : Graph[u]){
    DFS_assign(v, K, visited, Graph, comp);
  }
}

void DFS_mark(int u, vector<bool> & visited, vector<vector<int> > & Graph){
  if (visited[u]) return;
  visited[u] = true;

  for (int v : Graph[u]){
    DFS_mark(v, visited, Graph);
  }
}

void solve(){
  int N, M1, M2; cin >> N >> M1 >> M2;

  vector<vector<int> > F(N+1), G(N+1);
  for (int i=0; i<M1; ++i) {
    int u, v; cin >> u >> v;
    F[u].push_back(v);
    F[v].push_back(u);
  }
  for (int i=0; i<M2; ++i) {
    int u, v; cin >> u >> v;
    G[u].push_back(v);
    G[v].push_back(u);
  }

  vector<int> comp(N+1);
  vector<bool> visited(N+1, false);
  int cnt=1;
  for (int i=1; i<=N; ++i){
    if (!visited[i]){
      DFS_assign(i, cnt, visited, G, comp);
      ++cnt;
    }
  }
  
  int res=0;
  vector<vector<int> > H(N+1);
  for (int u=1; u<=N; ++u){
    for (int v : F[u]){
      if (comp[u] == comp[v]){
        H[u].push_back(v);
      } else {
        ++res;
      }
    }
  }
  res /= 2;

  visited.assign(N+1, false);
  int cmps=0;
  for (int i=1; i<=N; ++i){
    if (!visited[i]){
      cmps++;
      DFS_mark(i, visited, H);
    }
  }

  cout << res + cmps - (cnt-1) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}