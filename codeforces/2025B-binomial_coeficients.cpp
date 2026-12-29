#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9 + 7;

int pot(int a, int e){
  if (e == 0) return 1;

  int x = pot(a, e/2) % MOD;

  if (e%2==0){
    return x * x % MOD;
  } else {
    return x * x * a % MOD;
  }
}

void solve(){
  int K; cin >> K;

  cout << pot(2, K) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  int aux;
  for (int i=0; i<T;++i) cin >> aux;

  while(T--) solve();
  return 0;
}