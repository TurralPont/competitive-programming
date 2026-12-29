#include <iostream>
#include <string>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;
  string a; cin >> a;

  int mx='a'-1;
  for (int n : a) mx = max(n, mx);

  cout << mx - 'a' + 1 << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}