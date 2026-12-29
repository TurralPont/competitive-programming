#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

const int INF = 1e6;

int votes(char a, char b, char c){
  return ((a == 'A') + (b == 'A') + (c == 'A') > 1);
}

void solve(){
  int N; cin >> N;
  vector<string> T(2);
  cin >> T[0] >> T[1];

  vector<vector<int> > dp(N+4, vector<int>(3, 0)); // empieza en i, 0 -> arriba vacio, 1 -> abajo vacio, 2 -> ambas vacias
  for (int i=N-1; i>=0; --i){
    int lineUL, lineUR, lineDL, lineDR, edgeUR, edgeDR, edgeUL, edgeDL;
    lineUL = lineUR = lineDL = lineDR = edgeUR = edgeDR = edgeUL = edgeDL = -INF;

    if (i+1 < N){
      edgeUR = votes(T[0][i], T[0][i+1], T[1][i+1]);
      edgeDR = votes(T[1][i], T[1][i+1], T[0][i+1]);

      edgeUL = votes(T[0][i], T[1][i], T[0][i+1]);
      edgeDL = votes(T[1][i], T[0][i], T[1][i+1]);
    }
    if (i+2 < N){
      lineUL = votes(T[0][i], T[0][i+1], T[0][i+2]);
      lineDL = votes(T[1][i], T[1][i+1], T[1][i+2]);
    }
    if (i+3 < N){
      lineUR = votes(T[0][i+1], T[0][i+2], T[0][i+3]);
      lineDR = votes(T[1][i+1], T[1][i+2], T[1][i+3]);
    }

    dp[i][0] = max(dp[i+2][2] + edgeUR, dp[i+3][0] + lineUL + lineDR);
    dp[i][1] = max(dp[i+2][2] + edgeDR, dp[i+3][1] + lineDL + lineUR);
    dp[i][2] = max(dp[i+3][2] + lineUL + lineDL, max(dp[i+1][0] + edgeDL, dp[i+1][1] + edgeUL));
  }

  cout << dp[0][2] << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}