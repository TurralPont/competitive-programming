#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

void rebuild(int i, int j, vector<pi> & treasures, vector<vector<pi> > & dp){
  if (i >= treasures.size() || j >= dp[0].size()) return;

  if (dp[i][j] == dp[i+1][j]){
    rebuild(i+1, j, treasures, dp);
  } else {
    cout << treasures[i].first << ' ' << treasures[i].second << '\n';
    rebuild(i+1, j + treasures[i].first * 3, treasures, dp);
  }
}

bool solve(){
  int M; cin >> M;
  if (!cin) return false;

  int N; cin >> N;

  vector<pi> tesoros(N);
  for (int i=0; i<N; ++i){
    int p, v; cin >> p >> v;
    tesoros[i] = pi(p,v);
  }

  vector<vector<pi> > dp(N+1, vector<pi>(M+1, pi(0,0)));

  // dp[i][j] = max(dp[i+1][j], dp[i+1][j+2p_i] + v_i)
  for (int i=N-1; i>=0; --i){
    for (int j=M-1; j>=0; --j){ 
      if (tesoros[i].first * 3 + j <= M){
        pi sec = dp[i+1][j+ 3*tesoros[i].first];
        dp[i][j] = max(dp[i+1][j], pi(sec.first + tesoros[i].second, sec.second + 1));
      } else {
        dp[i][j] = dp[i+1][j];
      }
    }
  }

  cout << dp[0][0].first << '\n';
  cout << dp[0][0].second << '\n';
  rebuild(0, 0, tesoros, dp);

  cout << "---\n";
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}