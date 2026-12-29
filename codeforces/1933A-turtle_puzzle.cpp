#include <iostream>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  int res = 0;
  for (int i=0; i<N; ++i){
    int a; cin >> a;
    res += abs(a);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}