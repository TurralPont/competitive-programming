#include <iostream>
#include <vector>

using namespace std;

const int NP = 8;
const int opts[NP] = {0, 1, 2, 4, 5, 8, 9, 10};
// 0000 0001 0010 0100 0101 1000 1001 1010 

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  vector<vector<int> > Tabla(4, vector<int>(N));
  for (int i=0; i<4; ++i){
    for (int & x : Tabla[i]) cin >> x;
  }

  vector<vector<int> > dp(N+1, vector<int> (NP, 0)); // dp[i][j] --> desde la i columna con la formacion j previa
  // dp[i][j] = (opt[j] & opt[k] == 0 && k < 5) max(dp[i+1][k] + sum) 
  for (int i=N-1; i>=0; --i){
    for (int j=0; j<NP; ++j){

      int mx = 0;
      for (int k=0; k<NP; ++k){
        if (opts[j] & opts[k]) continue;

        int sum = 0;
        for (int l=0; l<4; ++l){
          if (opts[k] & (1 << l)) sum += Tabla[l][i];
        }

        mx = max(mx, dp[i+1][k] + sum);
      }
      dp[i][j] = mx;
    }
  }

  int res = 0;
  for (int i=0; i<NP; ++i) res = max(res, dp[0][i]);

  cout << res << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}