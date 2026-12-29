#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 998244353;

int dfs1(int i, int p, vector<vector<int>> & G, vector<int> & dp){
  int res = 1;
  for (int j : G[i]){
    if (j == p) continue;
    int child = dfs1(j, i, G, dp);
    res = (res * (child + 1)) % MOD;
  }
  dp[i] = res % MOD;
  return dp[i];
}

int dfs2(int i, int p, vector<vector<int>> & G, vector<int> & dp){
  int res = dp[i];
  for (int j : G[i]){
    if (j == p) continue;
    res = (res + dfs2(j, i, G, dp)) % MOD;
  }
  return res % MOD;
}

void solve(){
  int N; cin >> N;

  vector<vector<int> > G(N+1);
  for (int i=0; i<N-1; ++i){
    int u, v; cin >> u >> v;
    G[u].push_back(v);
    G[v].push_back(u);
  }

  int rt = 1;
  vector<int> dp(N+1, 0);

  dfs1(rt, rt, G, dp);
  int res = dfs2(rt, rt, G, dp);

  cout << (res + 1) % MOD << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
