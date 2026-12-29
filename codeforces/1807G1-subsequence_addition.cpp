#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX = 5000;

// 1 2 3 6 12 24 48 ... <-- max true sequence (top limit)

void solve(){
  int N; cin >> N;
  
  vector<int> a(N);
  for (int & x : a) cin >> x;
  sort(a.rbegin(), a.rend());

  if (a.back() != 1){
    cout << "NO\n";
    return;
  }

  vector<vector<bool> > dp(N+1, vector<bool>(MAX+1, false));
  dp[N][0] = true; dp[N-1][1] = true;
  // dp[i][j] = dp[i+1][j] || dp[i+1][j-a[i]]
  int actualMAX = 1;
  for (int i=N-2; i>=0; --i){
    if (!dp[i+1][a[i]]){
      cout << "NO\n";
      return;
    }
    actualMAX += a[i];

    for (int j=0; j<min(MAX, actualMAX)+1; ++j){
      if (j - a[i] >= 0){
        dp[i][j] = dp[i+1][j] || dp[i+1][j-a[i]];
      } else {
        dp[i][j] = dp[i+1][j];
      }
    }
  }

  cout << "YES\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}