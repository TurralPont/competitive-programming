#include <iostream>
#include <vector>

using namespace std;


#define int long long

const double INF = 3e18;

void solve() {
  int N; cin >> N;

  vector<int> m(N), t(N);
  for (int & x : m) cin >> x;
  for (int & x : t) cin >> x;

  int mn=INF, mx=0;
  for (int i=0; i<N; ++i){
    mn = min(mn, m[i] - t[i]);
    mx = max(mx, m[i] + t[i]);
  }

  int res = mx+mn;
  cout << res/2 << (res % 2 == 0 ? "\n" : ".5\n");
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
