#include <iostream>

using namespace std;

#define int long long

void solve(){
  int X, N; cin >> X >> N;

  cout << (N % 2 == 0 ? 0 : X) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}