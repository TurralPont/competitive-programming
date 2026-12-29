#include <iostream>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;

  cout << N*M + 1 << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}