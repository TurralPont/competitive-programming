#include <iostream>

using namespace std;

#define int long long

void solve(){
  int K, X; cin >> K >> X;

  cout << X * (1 << K) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}