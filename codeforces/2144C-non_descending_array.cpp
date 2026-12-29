#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 998244353;
const int INF = 1e5;

void solve(){
  int N; cin >> N;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;
  a.push_back(INF); b.push_back(INF);

  vector<vector<int> > dp(N+1, vector<int>(2, 0)); // pairs in [i, N] with swapped on i (0,1)=(false,true)
  dp[N][0] = dp[N][1] = 1;
  for (int i=N-1; i>=0; --i){
    if (a[i] <= a[i+1] && b[i] <= b[i+1]){
      dp[i][0]+=dp[i+1][0];
      dp[i][1]+=dp[i+1][1];
    }

    if (b[i] <= a[i+1] && a[i] <= b[i+1]){
      dp[i][1]+=dp[i+1][0];
      dp[i][0]+=dp[i+1][1];
    }

    dp[i][0]%=MOD;
    dp[i][1]%=MOD;
  }

  cout << (dp[0][0] + dp[0][1]) / 2 % MOD << '\n'; // * 2^-1 because we count when the end (two INF) switch 
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}