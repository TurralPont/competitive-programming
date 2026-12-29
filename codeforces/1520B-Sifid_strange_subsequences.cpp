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

  int ix=0;
  while(ix < N && a[ix] <= 0) ++ix;

  if (ix == 0){
    cout << "1\n";
    return;
  }
  if (ix == N){
    cout << N << '\n';
    return;
  }

  int mnDif=2e9+1;
  for (int i=1; i<=ix; ++i){
    mnDif = min(mnDif, abs(a[i] - a[i-1]));
  }
  
  cout << ix + (a[ix] <= mnDif) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}