#include <iostream>
#include <vector>

using namespace std; 

// Fubini numbers (i found out about it later)

const int MOD = 46337; 
vector<int> dp(1000+1, -1);

vector<vector<int> > cDp(1000+1, vector<int>(1000+1, -1));

int C(int n, int m){
  if (m > n || n < 0 || m < 0) return 0;
  if (m == 0 || m == n) return 1;

  if (cDp[n][m] != -1) return cDp[n][m];

  int sum = C(n-1, m) + C(n-1, m-1);
  return cDp[n][m] = sum % MOD;
}

int getDp(int n){
  if (dp[n] != -1) return dp[n];

  int sum = 0;
  for (int k=1; k<=n; ++k){
    sum += ((C(n, k) % MOD) * (getDp(n - k) % MOD)) % MOD; 
  }

  return dp[n] = sum % MOD;
}

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  cout << getDp(N) % MOD << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  dp[0] = 1;
  dp[1] = 1;

  while(solve());
  return 0;
}