#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

int index(char a){
  switch(a){
    case 'A':
      return 0;
    case 'C':
      return 1;
    case 'G':
      return 2;
    case 'T':
      return 3;
    case '-':
      return 4;
  }
  return -1;
}

int p(char a, char b, vector<vector<int> > & vals){
  return vals[index(a)][index(b)];
}

int maxPoints(string A, string B, vector<vector<int> > & vals){
  int N = A.size(), M = B.size();
  vector<vector<int> > dp(N+1, vector<int>(M+1, 0)); 
  
  for (int j=M-1; j>=0; --j){
    dp[N][j] = dp[N][j+1] + p('-', B[j], vals);
  } 
  for (int i=N-1; i>=0; --i){
    dp[i][M] = dp[i+1][M] + p(A[i], '-', vals);
  } 

  for (int i=N-1; i>=0; --i){
    for (int j=M-1; j>=0; --j){
      dp[i][j] = max(dp[i+1][j] + p(A[i], '-', vals), max(dp[i][j+1] + p('-', B[j], vals), dp[i+1][j+1] + p(A[i], B[j], vals)));
    }
  }

  return dp[0][0];
} 

void solve(){
  vector<vector<int> > values(5, vector<int>(5));
  for (int i=0; i<5; ++i){
    for (int j=0; j<5; ++j){
      cin >> values[i][j];
    }
  }

  int Q; cin >> Q;
  while(Q--){
    string A, B; cin >> A >> B;

    cout << maxPoints(A, B, values) << '\n';
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}