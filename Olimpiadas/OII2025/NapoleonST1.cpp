#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int MAX = 1001;

bool hasWays(int i, int j, int k, int O,  vector<vector<vector<bool> > > & dp, vector<int> & IF, vector<int> & EC){
  if (i == 0) return O == 0 && j==0 && k==0;

  int nj = j - IF[i-1], nk = k - EC[i-1];
  if(nj >= 0 && nk >= 0){
    return (dp[i-1][nj][nk] && hasWays(i-1, nj, nk, O-1, dp, IF, EC)) || hasWays(i-1, j, k, O, dp, IF, EC);
  } else {
    return hasWays(i-1, j, k, O, dp, IF, EC);
  }
}

void solve(){
  int N; cin >> N; // se podia hacer como Monedas, haciendo pi sum, y ese es el maximo de ambos

  vector<int> IF(N), EC(N);
  for (int & x : IF) cin >> x;
  for (int & x : EC) cin >> x;

  vector<vector<vector<bool> > > dp(N+1, vector<vector<bool> >(MAX, vector<bool> (MAX, false)));
  
  dp[0][0][0] = true;
  for (int i=1; i<=N; ++i){
    dp[i][0][0] = true;

    for (int j=0; j<MAX; ++j){
      for (int k=0; k<MAX; ++k){
        int nj = j - IF[i-1], nk = k - EC[i-1];

        if(nj >= 0 && nk >= 0){
          dp[i][j][k] = dp[i-1][nj][nk] || dp[i-1][j][k];
        } else {
          dp[i][j][k] = dp[i-1][j][k];
        }
      }
    }
  }

  int S; cin >> S;
  while(S--){
    int O,K,I,E; cin >> O >> K >> I >> E;
    if (!dp[N][I][E] || O < K || K > N){
      cout << "NO\n";
      continue;
    }

    cout << (hasWays(N, I, E, K, dp, IF, EC) ? "YES\n" : "NO\n");
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}