#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e18;

void solve(){
  int N, M; cin >> N >> M;

  vector<int> a(N), b(M);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;

  vector<vector<int> > next(N, vector<int>(M));
  for (int j=0; j<M; j++) {
    int ni = -1, sum = 0;
    for (int i=0; i<N; i++) {
      while (ni < N && sum <= b[j]) sum += a[++ni];
      next[i][j] = ni;
      sum -= a[i];
    }
  }

  vector<vector<int> > dp(N+1, vector<int>(M, INF));
  // dp[i][j] -> minimo de operaciones teniendo [i, N] de a y k = j;
  // dp[i][j] = min(dp[i][j+1], dp[ni][j] + M-j) --> sum([i, ni)) <= b[j] (max value for ni)
  // ni > i
  // i == N : 0

  for (int j=0; j<M; ++j) dp[N][j] = 0;

  for (int i=N-1; i>=0; --i){
    for (int j=M-1; j>=0; --j){
      if (a[i] > b[j]){
        continue;
      }

      int ni = next[i][j];
      if (j == M-1){
        dp[i][j] = dp[ni][j] + M-j-1;
      } else {
        dp[i][j] = min(dp[i][j+1], dp[ni][j] + M-j-1);
      }
    }
  }

  int res = dp[0][0];
  cout << (res >= INF ? -1 : res) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}