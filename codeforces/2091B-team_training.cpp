#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, X; cin >> N >> X;

  vector<int> a(N);
  for (int & x : a) cin >> x;
  sort(a.rbegin(), a.rend());

  int ix=0;
  int res = 0;
  while(ix < N){
    int count=1;
    while (ix < N && count * a[ix] < X){
      ++ix;
      ++count;
    }
    if (ix < N) ++res;

    ++ix;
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