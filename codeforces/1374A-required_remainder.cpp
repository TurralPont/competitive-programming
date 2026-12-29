#include <iostream>

using namespace std;

#define int long long

void solve(){
  int x, y, n; cin >> x >> y >> n;

  cout << ((n + x - y) / x) * x - x + y << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}