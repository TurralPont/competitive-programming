#include <iostream>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;

  int res=0;
  int prevA = 0, pos=0;
  for (int i=0; i<N; ++i){
    int a, b; cin >> a >> b;
    int t = a - prevA;

    res += t - ((t%2)^(pos != b));

    prevA = a;
    pos = b;
  }
  res += M-prevA;

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}