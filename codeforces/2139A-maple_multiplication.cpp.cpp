#include <iostream>

using namespace std;

#define int long long

void solve(){
  int a, b; cin >> a >> b;

  if (a == b){
    cout << "0\n";
  } else if (b % a == 0 || a % b == 0){
    cout << "1\n";
  } else {
    cout << "2\n";
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}