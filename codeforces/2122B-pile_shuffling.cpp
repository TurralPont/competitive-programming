#include <iostream>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  int res = 0;
  for (int i=0; i<N; ++i){
    int a, b, c, d; cin >> a >> b >> c >> d;

    res += (b > d ? b-d + min(a,c) : 0) + (a > c ? a-c : 0); // si necesitamos, nos los donan otros que no quieran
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