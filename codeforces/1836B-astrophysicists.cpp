#include <iostream>
#include <string>

using namespace std;

#define int long long

int rest(int num, int G){
  int r = num % G;

  if (r >= G / 2 + (G % 2 != 0)){
    return -(G - r);
  } else {
    return +r;
  }
}

void solve(){
  int N, K, G; cin >> N >> K >> G;

  int mn = G / 2 - (G % 2 == 0);

  cout << min(mn * (N-1) + rest(K*G - mn * (N-1), G), K*G) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}