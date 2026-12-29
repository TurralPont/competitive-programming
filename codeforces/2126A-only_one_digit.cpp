#include <iostream>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  int mn=9;
  while (N > 0){
    mn = min(mn, N%10);
    N/=10;
  }

  cout << mn << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}