#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K; // m=N; x=K

  int MAX_H = 0;
  vector<int> c(N), h(N);
  for (int i=0; i<N; ++i){
    cin >> c[i] >> h[i];
    MAX_H += h[i];
  }

  vector<int> dp(MAX_H+1, -1);
  dp[0] = 0;
  for (int i=0; i<N; ++i){
    for (int j=MAX_H; j>=0; --j){
      int res = -1;
      if (dp[j] != -1){
        res = max(res, dp[j]+K);
      }
      if (j >= h[i] && dp[j-h[i]] >= c[i]){
        res = max(res, dp[j-h[i]] - c[i] + K);
      }
      dp[j] = res;
    }
  }

  int ans;
  for (int i=MAX_H; i>=0; --i){
    if (dp[i] != -1) {
      ans = i;
      break;
    }
  }

  cout << ans << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}