#include <iostream>

using namespace std;

#define int long long

void solve(){
  int N, M, X, Y; cin >> N >> M >> X >> Y;

  int aux;
  for (int i=0; i<N+M; ++i) cin >> aux;

  cout << N+M << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}