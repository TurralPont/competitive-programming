#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool solve(){
  int N, M; cin >> N >> M;
  if (!cin) return false;

  vector<string> Mapa(N);
  for (string & str : Mapa) cin >> str;

  vector<int> dp(M, 0);
  for (int i=M-1; i>=0; --i){
    if (Mapa[N-1][i] == 'X') break;

    dp[i] = 1;
  }

  for (int i=N-2; i>=0; --i){
    if (Mapa[i][M-1] == 'X') dp[M-1] = 0;
    for (int j=M-2; j>=0; --j){
      
      if (Mapa[i][j] == 'X') {
        dp[j] = 0;
        continue;
      }

      dp[j] += dp[j+1];
    }
  }

  cout << dp[0] << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}