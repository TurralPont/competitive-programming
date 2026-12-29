#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

void dfs1(int u, vector<vector<int> > & G, vector<bool> & visited, vector<int> & order){
  if (visited[u]) return;
  visited[u] = true;

  for (int v : G[u]){
    dfs1(v, G, visited, order);
  }
  order.push_back(u);
}

void dfs2(int u, int K, vector<vector<int> > & H, vector<int> & SCC, vector<int> & sizeSCC){
  if (SCC[u] != -1) return;
  SCC[u] = K;
  sizeSCC[K]++;

  for (int v : H[u]){
    dfs2(v, K, H, SCC, sizeSCC);
  }
}

int dfs3(int u, vector<vector<int> > & DAG, vector<int> & sizeSCC, vector<int> & dp){
  if (dp[u] != -1) return dp[u];
  dp[u] = sizeSCC[u];

  for (int v : DAG[u]){
    dp[u] += dfs3(v, DAG, sizeSCC, dp);
  }

  return dp[u];
}

void solve(){
  int N, M; cin >> N >> M;

  vector<pi> edges(M);
  vector<vector<int> > G(N+1), H(N+1);
  for (int i=0; i<M; ++i){
    int a, b; cin >> a >> b;

    edges[i] = pi(a,b);
    G[a].push_back(b);
    H[b].push_back(a);
  }

  vector<bool> visited(N+1, false);
  vector<int> order;
  for (int i=1; i<=N; ++i){
    dfs1(i, G, visited, order);
  }

  vector<int> SCC(N+1, -1);
  vector<int> sizeSCC;
  int K=0;
  for (int i=N-1; i>=0; --i){
    if (SCC[order[i]] != -1) continue;

    sizeSCC.push_back(0);
    dfs2(order[i], K, H, SCC, sizeSCC);
    ++K;
  }

  vector<vector<int> > DAG(K);
  for (pi par : edges){
    int u = SCC[par.first], v = SCC[par.second];

    if (u != v){
      DAG[u].push_back(v);
    }
  }

  vector<int> dp(K, -1);
  int res = 0;
  for (int i=0; i<K; ++i){
    dfs3(i, DAG, sizeSCC, dp);
  }

  for (int i=1; i<=N; ++i){
    int comp = SCC[i];
    cout << dp[comp]-1 << '\n';
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}