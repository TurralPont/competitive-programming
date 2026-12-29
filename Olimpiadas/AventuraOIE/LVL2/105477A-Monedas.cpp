#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;
  sort(a.begin(), a.end());

  int sum=0; // sum --> maximo que se pueda pagar todas las cantidades menores o iguales con las primeras i-1 monedas
  for (int i=0; i<N; ++i){
    if (sum+1 < a[i]){ // my mind was going brrrrr
      cout << sum + 1 << '\n';
      return;
    }

    sum += a[i];
  }

  cout << sum + 1 << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}