#include <iostream>
#include <vector>
#include <stack>

using namespace std;

void dfs1(int u, vector<vector<int> > & G, vector<bool> & visited, stack<int> & explored){
  if (visited[u]) return;
  visited[u] = true;

  for (int v : G[u]){
    dfs1(v, G, visited, explored);
  }
  explored.push(u);
}


void dfs2(int u, int K, vector<vector<int> > & H, vector<int> & SCC){
  if (SCC[u] != -1) return;
  SCC[u] = K;

  for (int v : H[u]){
    dfs2(v, K, H, SCC);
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

  stack<int> explored;
  vector<bool> visited(N+1, false);
  for (int i=1; i<=N; ++i) {
    dfs1(i, G, visited, explored);
  }

  vector<int> SCC(N+1, -1);
  int K=0;
  while(!explored.empty()){
    int u = explored.top(); explored.pop();

    if (SCC[u] != -1) continue;

    ++K;
    dfs2(u, K, H, SCC);
  }

  cout << K << '\n';
  for (int i=1; i<=N; ++i) cout << SCC[i] << ' ';
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}