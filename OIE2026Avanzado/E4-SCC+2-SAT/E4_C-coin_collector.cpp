#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

void dfs1(int u, vector<vector<int> > & G, vector<bool> & visited, vector<int> & order){
  if (visited[u]) return;
  visited[u] = true;

  for (int v : G[u]){
    dfs1(v, G, visited, order);
  }
  order.push_back(u);
}

void dfs2(int u, int K, vector<vector<int> > & H, vector<int> & SCC, vector<int> & coinsV, vector<int> & coinsSCC){
  if (SCC[u] != -1) return;
  SCC[u] = K;
  coinsSCC[K] += coinsV[u];

  for (int v : H[u]){
    dfs2(v, K, H, SCC, coinsV, coinsSCC);
  }
}

int dfs3(int u, vector<vector<int> > & DAG, vector<int> & coinsSCC, vector<int> & dp){
  if (dp[u] != -1) return dp[u];
  dp[u] = coinsSCC[u];

  int add=0;
  for (int v : DAG[u]){
    add = max(add, dfs3(v, DAG, coinsSCC, dp));
  }

  dp[u] += add;
  return dp[u];
}

void solve(){
  int N, M; cin >> N >> M;

  vector<int> coinsV(N+1);
  for (int i=1; i<=N; ++i){
    cin >> coinsV[i];
  }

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
  vector<int> coinsSCC;
  int K=0;
  for (int i=N-1; i>=0; --i){
    if (SCC[order[i]] != -1) continue;

    coinsSCC.push_back(0);
    dfs2(order[i], K, H, SCC, coinsV, coinsSCC);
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
    res = max(res, dfs3(i, DAG, coinsSCC, dp));
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}

/*
11 9
1 2 3 4 5 6 7 8 9 10 0
2 10
10 5
5 3
3 1
1 7
7 4
4 9
8 9
6 1
*/