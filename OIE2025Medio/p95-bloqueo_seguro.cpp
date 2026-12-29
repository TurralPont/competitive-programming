#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9 + 7;

int V(int n, int m){
  if (m > n) return 0;

  int res = 1;
  for (int i=n-m + 1; i<=n; ++i){ 
    res = (res * i) % MOD;
  }

  return res % MOD;
}

void solve(){
 int T, A, B; cin >> T >> A >> B;

  int res = 0;
  for (int i=A; i<=B; ++i){
    res = (res + V(T*T, i)) % MOD;
  }

  cout << res % MOD << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}