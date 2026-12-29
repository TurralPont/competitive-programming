#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define int long long
#define pi pair<int,int>

void solve() {
  int N, M; cin >> N >> M;

  vector<pi> vec(N);
  for (pi &x : vec) cin >> x.first;
  for (pi &x : vec) cin >> x.second;
  sort(vec.begin(), vec.end());

  int res = 0;
  for (int i = 0; i < N; ++i) {
    int x = vec[i].first, c1 = vec[i].second;
    res = max(res, x * min(c1, M / x));

    if (i + 1 < N && vec[i + 1].first == x + 1) {
      int y = x + 1, c2 = vec[i + 1].second;
      int a = min(c1, M / x);
      int b = min(c2, (M - a * x) / y);

      int coins = M - (a * x + b * y);
      int k = min(a, min(c2 - b, coins));
      res = max(res, (a - k) * x + (b + k) * y);
    }
  }

  cout << res << '\n';
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
