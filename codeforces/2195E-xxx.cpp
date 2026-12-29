#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9+7;

int dfs1(int i, vector<vector<int> > & G, vector<int> & dp1){
  if (G[i][0] == 0 && G[i][1] == 0){
    return dp1[i] = 1;
  }

  return dp1[i] = ((dfs1(G[i][0], G, dp1) + dfs1(G[i][1], G, dp1) + 3) % MOD);
}

void dfs2(int i, int p, vector<vector<int> > & G, vector<int> & dp1, vector<int> & dp2){
  dp2[i] = (dp2[p] + dp1[i])%MOD;

  for (int j : G[i]){
    if (j == 0) continue;

    dfs2(j, i, G, dp1, dp2);
  }
}

void solve(){
  int N; cin >> N;

  vector<vector<int> > G(N+1, vector<int>(2)); 
  for (int i=1; i<=N; ++i){
    int l, r; cin >> l >> r;

    G[i][0] = l;
    G[i][1] = r;
  }

  vector<int> dp1(N+1);
  dfs1(1, G, dp1);

  vector<int> dp2(N+1);
  dp2[0] = 0;
  dfs2(1, 0, G, dp1, dp2);

  for (int i=1; i<=N; ++i) cout << dp2[i] << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}