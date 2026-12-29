#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MAX = 2000000+1;
const int MOD = 1e9+7;

vector<int> dp(MAX, -1);

int D(int n){
  if (n==0) return 1;
  if (n == 1) return 0;

  if (dp[n] != -1) return dp[n];

  return dp[n] = ((n-1) * ((D(n-1) + D(n-2)) % MOD)) % MOD;
}

void solve(){
  int N; cin >> N;

  cout << D(N) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}