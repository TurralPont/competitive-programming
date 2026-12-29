#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;

  vector<int> a(N);
  for (int & x : a) cin >> x;
  sort(a.rbegin(), a.rend());

  int res = 0;
  for (int i=0; i<min(N, M); ++i){
    res += a[i]*(M-i);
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