#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

const int MOD = 1e9 + 7;

pi operator+(pi a, pi b) {
  return pi((a.first + b.first) % MOD, (a.second + b.second) % MOD);
}

vector<vector<vector<pi> > > dp;

void solve() {
  int L, H; cin >> L >> H;
  cout << dp[H][2 * L][0].first << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  dp.assign(201, vector<vector<pi> >(401, vector<pi>(201, pi(0, 0))));

  for (int H = 1; H <= 200; ++H) {
    dp[H][0][0] = pi(0, 1);  

    for (int i = 1; i <= 400; ++i) {
      dp[H][i][H].first = dp[H][i][H].second = dp[H][i - 1][H - 1].second;
      dp[H][i][0] = dp[H][i - 1][1];

      for (int j = 1; j < H; ++j) {
        dp[H][i][j] = dp[H][i - 1][j - 1] + dp[H][i - 1][j + 1];
      }
    }
  }

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
