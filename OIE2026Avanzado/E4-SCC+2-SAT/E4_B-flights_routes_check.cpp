#include <iostream>
#include <vector>
#include <stack>

using namespace std;

void dfs(int u, vector<vector<int> > & G, vector<bool> & visited){
  if (visited[u]) return;
  visited[u] = true;

  for (int v : G[u]){
    dfs(v, G, visited);
  }
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > G(N+1), H(N+1); // H = G^R
  for (int i=0; i<M; ++i){
    int a, b; cin >> a >> b;

    G[a].push_back(b);
    H[b].push_back(a);
  }

  vector<bool> visited(N+1, false);
  int last;
  for (int i=1; i<=N; ++i){
    if (!visited[i]){
      last = i;
      dfs(i, G, visited);
    }
  }

  visited.assign(N+1, false);
  dfs(last, H, visited);

  for (int i=1; i<=N; ++i){
    if (!visited[i]){
      cout << "NO\n";
      cout << i << ' ' << last << '\n';
      return;
    }
  }

  cout << "YES\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}