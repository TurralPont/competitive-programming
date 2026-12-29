#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, K, Q; cin >> N >> K >> Q;
  
  vector<int> a(K+1), b(K+1); a[0] = b[0] = 0;
  for (int i=1; i<K+1; ++i) cin >> a[i];
  for (int i=1; i<K+1; ++i) cin >> b[i];

  for (int i=0; i<Q; ++i){
    int D; cin >> D;

    int prev = upper_bound(a.begin(), a.end(), D) - a.begin() -1;

    if (a[prev] == D) {
      cout << b[prev] << ' ';
      continue;
    }
    // v0 + e / h = v0 + (S - S0) / (∆S / ∆t) =  v0 + (S - S0) * (∆S / ∆t)^-1 = v0 + (S - S0) * (∆t / ∆S)  
    cout << b[prev] + (D - a[prev]) * (b[prev+1] - b[prev]) / (a[prev+1] - a[prev]) << ' ';  // v = e/h -> h = e / v
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}