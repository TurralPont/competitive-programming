#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int a,b,c; cin >> a >> b >> c;

  cout << a + b + c - max(a, max(b,c)) - min(a, min(b,c)) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}