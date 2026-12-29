#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int n,s,r; cin >> n >> s >> r;

  int mx = s-r;
  cout << mx << ' ';

  int res = r-n+1;
  for (int i=1; i<n; ++i){
    if (res >= mx){
      cout << mx << ' ';
      res -= (mx-1);
    } else if (res > 0){
      cout << res+1 << ' ';
      res -= res;
    } else {
      cout << 1 << ' ';
    }
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}