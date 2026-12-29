#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;

  string s; cin >> s;
  s += '0';

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<vector<int> > dp(N+1, vector<int>(2, 0)); // dp[i][j] -> desde i, donde s_i = j

  for (int i=N-1; i>=0; --i){
    int nxt = s[i+1]-'0';

    dp[i][1] = dp[i+1][nxt] + a[i];

    dp[i][0] = dp[i+1][nxt];
    if (nxt == 1){
      dp[i][0] = max(dp[i][0], dp[i+1][0] + a[i]);
    }
  }

  cout << dp[0][s[0]-'0'] << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}