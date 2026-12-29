#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N, M; cin >> N >> M;

  vector<int> dp(M+1, 0);
  dp[0] = 1;

  for (int i=1; i<=N; ++i){
    for (int j=M; j>=0; --j){
      for (int k=i; j >= k; k+=i){
        dp[j] += dp[j-k];
      }
    }
  }

  cout << dp[M] << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}