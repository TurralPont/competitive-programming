#include <iostream>

using namespace std;

#define int long long

int minAbs(int a, int b){
  return (abs(a) < abs(b) ? a : b);
}

int d(int a, int m){
  return minAbs(m - (m/a) * a, m - (m/a) * a - a);
}

void solve(){
  int l, r, m; cin >> l >> r >> m;

  int div = l, mnDist = (l > m ? m - l : d(l, m));
  for (int i=l+1; i<=min(m, r); ++i){
    int actual = d(i, m);

    if (abs(actual) < abs(mnDist)){
      div = i;
      mnDist = actual;
    }
  }

  cout << div << ' ' << (mnDist < 0 ? l : mnDist + l) << ' ' << (mnDist < 0 ? l - mnDist : l) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}