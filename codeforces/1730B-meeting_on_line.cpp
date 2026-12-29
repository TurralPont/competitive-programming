#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

#define int long long

const double INF = 3e18;
const double ERROR = 1e-6;

double inTime(double T, vector<int> & m, vector<int> & t, int N) {
  double l = 0, r = INF;

  for (int i=0; i<N; ++i){
    double nt = T - t[i];

    if (nt < 0.0) return -1;

    double nl = (double)m[i] - nt, nr = (double)m[i] + nt;
    if (nr < l || r < nl) return -1;

    l = max(l, nl);
    r = min(r, nr);

    if (l > r) return -1;
  }

  return (l+r)/2;
}

void solve() {
  int N; cin >> N;

  vector<int> m(N), t(N);
  for (int & x : m) cin >> x;
  for (int & x : t) cin >> x;

  double l = 0, r = INF, mid;
  double pos; 

  int i=0;
  while (i < 500) {
    mid = (l + r) / 2;  

    double nPos = inTime(mid, m, t, N);
    if (nPos != -1) {
      r = mid;

      pos = nPos;
    } else {
      l = mid;
    }

    ++i;
  } 

  cout << fixed << setprecision(10) << pos << '\n';
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
