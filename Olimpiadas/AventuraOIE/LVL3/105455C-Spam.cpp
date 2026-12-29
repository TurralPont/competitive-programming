#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int INF = 3e18;

bool inTime(int t, vector<int> & m, vector<int> & p, int N, int M) {
  int pos = 0;
  for (int i = 0; i < M; ++i) {
    if (m[pos] >= p[i]) {
      pos = upper_bound(m.begin(), m.end(), p[i] + t) - m.begin();
    } else {
      int d = p[i] - m[pos];
      if (d > t) return false;

      int plus = max(t-2*d, (t-d)/2); // d + 2x <= t -> x <= (t-d)/2 or 2d + x <= t -> x <= t - 2d
      pos = upper_bound(m.begin(), m.end(), p[i] + plus) - m.begin();
    }

    if (pos >= N) return true;
  }

  return pos >= N;
}

void solve() {
  int N, M; cin >> N >> M;

  vector<int> m(N), p(M);
  for (int & x : m) cin >> x;
  for (int & x : p) cin >> x;

  sort(m.begin(), m.end());
  sort(p.begin(), p.end());

  int l = 0, r = INF, mid;
  while (l < r) {
    mid = (l + r) / 2;

    if (inTime(mid, m, p, N, M)) {
      r = mid;
    } else {
      l = mid+1;
    }
  }

  cout << l << '\n';
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
