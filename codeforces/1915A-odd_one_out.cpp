#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int a,b,c; cin >> a >> b >> c;

  if (a == b){
    cout << c;
  } else if (a==c) {
    cout << b;
  } else {
    cout << a;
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