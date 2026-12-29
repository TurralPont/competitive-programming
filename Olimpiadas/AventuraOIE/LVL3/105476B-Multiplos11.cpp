#include <iostream>
#include <vector>
#include <string>

using namespace std; 

#define int long long

void solve(){
  int N; cin >> N;
  string str; cin >> str;

  vector<int> dp(N+1);
  dp[N] = dp[N-1] = 0;

  for (int i=N-1; i>=0; --i){
    int p = 0, ip = 0;
    for (int j=i; j<=N; ++j){
      if (j==N){
        dp[i] = 0;
        break;
      }

      if (j % 2 == 0){
        p += str[j] - '0';
      } else {
        ip += str[j] - '0';
      }

      if (abs(p-ip) % 11 == 0){ // contamos 0 como multiplo de 11
        dp[i] = 1 + dp[j+1];
        break;
      }
    }
  }

  int res = 0;
  for (int n : dp) res += n;

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}