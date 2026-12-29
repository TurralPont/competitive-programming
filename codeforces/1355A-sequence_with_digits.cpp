#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K;

  int mx, mn, aux;
  while(--K){ // K-1 iteraciones max, pero acotado por el cero
    aux = N;
    mn = 10; mx = -1;

    while(aux > 0){
      int dg = aux % 10;
      aux /= 10;

      mx = max(mx, dg);
      mn = min(mn, dg);
    }

    if (mn == 0) break;

    N += mn*mx;
  }

  cout << N << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}