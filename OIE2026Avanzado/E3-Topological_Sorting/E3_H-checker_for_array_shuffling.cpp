#include <iostream>
#include <vector>

using namespace std;

bool DFS(int u, vector<vector<int> > & G, vector<int> & visited){
  if (visited[u] == 1) return false; // doesn't happen
  if (visited[u] == -1) return true;
  visited[u] = -1;

  bool res = false;
  for (int v : G[u]){
    res |= DFS(v, G, visited);
  }

  visited[u] = 1;
  return res;
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<vector<int> > G(N+1);
  for (int i=0; i<N; ++i){
    int u = a[i];
    int v; cin >> v;

    G[u].push_back(v);
  }

  int mx=0;
  int root=-1;
  for (int i=1; i<=N; ++i){
    int sz = G[i].size();

    if (mx < sz){
      mx = sz;
      root = i;
    }
  }
  mx = N - mx;

  vector<int> visited(N+1, 0); visited[root] = 1;
  for (int n : G[root]){
    if (DFS(n, G, visited)){
      cout << "WA\n";
      return;
    }
  }

  for (int i=1; i<=N; ++i){
    if (visited[i] != 1 && !G[i].empty()){
      cout << "WA\n";
      return;
    }
  }

  cout << "AC\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}