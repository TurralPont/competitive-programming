#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<int> cubos(N);
  for (int & x : cubos) cin >> x;

  vector<vector<int> > dp(N+1, vector<int>(N+1, 0));
  // dp[i][j] --> maximo comido de los cubos [i, j]
  for (int i=N-1; i>=0; --i){
    for (int j=0; j<N; ++j){
      if (i > j) continue;
      else if (i==j){
        dp[i][j] = cubos[i];
        continue;
      } else if (i + 1 == j){
        dp[i][j] = max(cubos[i], cubos[j]);
      }
      
      int leftLeft = max(cubos[i+1], cubos[j]) == cubos[i+1];
      int rightRight = max(cubos[i], cubos[j - 1]) == cubos[j-1];
      int dpLeft = dp[i+1 + (leftLeft)][j - (!leftLeft)] + cubos[i];
      int dpRight = dp[i + (!rightRight)][j-1 - rightRight] + cubos[j];  // Hell yeah

      dp[i][j] = max(dpLeft, dpRight);
    }
  }

  cout << dp[0][N-1] << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}