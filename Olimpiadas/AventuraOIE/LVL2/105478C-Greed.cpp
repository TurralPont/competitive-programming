#include <iostream>
#include <vector>

using namespace std;

#define int long long

#define vi vector<int>
#define vii vector<vi>

void solve(){
  int N, C; cin >> N >> C;
  vii at(N);
  
  for (int i=0; i<N; ++i){
    int m; cin >> m;

    for (int j=0; j<m; ++j){
      int n; cin >> n;
      at[i].push_back(n);
    }
  }

  vii dp(N+1, vector<int>(C+1, 0));
  for (int k=C-15; k>=0; --k){
    for (int i=N-1; i>=0; --i){
      dp[i][k] = dp[i+1][k];
      int p = 0, ata = 0;
      for (int j=0; j<at[i].size(); ++j){
        ata += at[i][j]; p += 15;
        if (k + p > C) break;
        dp[i][k] = max(dp[i][k], dp[i+1][k+p] + ata);
      }
    }
  }

  cout << dp[0][0] << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}