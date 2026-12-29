#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

vector<vector<pi> > Grafo;
vector<int> visited;

bool DFS(int i, int c, int K){
  if (visited[i] != -1) return visited[i] == c;
  visited[i] = c;

  bool res = true;
  for (pi par : Grafo[i]){
    int v = par.first, w = par.second;

    if (w > K) res &= DFS(v, c^1, K);
  }

  return res;
}

void solve(){
  int N, M; cin >> N >> M;
  visited.assign(N+1, -1);
  Grafo.assign(N+1, vector<pi>());

  int mx = 0;
  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;

    Grafo[u].push_back(pi(v,w));
    Grafo[v].push_back(pi(u,w));

    mx = max(w, mx);
  }

  int l = 0, r = mx+1;
  int mid;
  while(l < r){
    mid = (l+r) / 2;

    bool res = true;
    visited.assign(N+1, -1);
    for (int i=1; i<=N; ++i) {
      if (visited[i] == -1) res &= DFS(i, 0, mid);
    }

    if (res){
      r = mid;
    } else {
      l = mid + 1;
    }
  }

  cout << r << '\n';
  
  // binary search, DFS(int i, int color, int K)
  // se mira si es bipartito ignorando conexiones de coste <= K
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}