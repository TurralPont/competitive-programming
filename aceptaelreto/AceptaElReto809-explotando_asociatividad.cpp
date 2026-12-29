#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

bool solve() {
  int N; cin >> N;
  if (!cin) return false;

  vector<int> A(N+1);
  for (int & x : A) cin >> x;

  vector<vector<int> > dpMax(N, vector<int>(N, 0));
  vector<vector<int> > dpMin(N, vector<int>(N, INF));

  for (int i=0; i<N; ++i) dpMin[i][i] = 0;

  for (int i = N - 1; i >= 0; --i) {
    for (int j = i + 1; j < N; ++j) {
      for (int k = i; k < j; ++k) {
        dpMax[i][j] = max(dpMax[i][j], dpMax[i][k] + dpMax[k+1][j] + A[i] * A[k+1] * A[j+1]);
        dpMin[i][j] = min(dpMin[i][j], dpMin[i][k] + dpMin[k+1][j] + A[i] * A[k+1] * A[j+1]);
      }
    }
  }

  cout << dpMin[0][N - 1] << ' ' << dpMax[0][N - 1] << '\n';
  return true;
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}
