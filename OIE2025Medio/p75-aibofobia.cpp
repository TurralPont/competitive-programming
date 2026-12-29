#include <iostream>
#include <vector>
#include <string>

using namespace std;

void rebuild(int i, int j, vector<vector<int> > & dp, string & word){
  if (i > j) return;
  else if (i==j){
    cout << word[i];
  } else if (word[i] == word[j]){
    cout << word[i];
    rebuild(i+1, j-1, dp, word);
    cout << word[j]; 
  } else if (dp[i+1][j] <= dp[i][j-1]){
    cout << word[i];
    rebuild(i+1, j, dp, word);
    cout << word[i]; 
  } else {
    cout << word[j];
    rebuild(i, j-1, dp, word);
    cout << word[j]; 
  }
}

bool solve(){
  string word; cin >> word;
  if (!cin) return false;

  int N = word.size();
  vector<vector<int> > dp(N, vector<int>(N, -1));
  for (int i=N-1; i>=0; --i){
    for (int j=0; j<N; ++j){
      if (j <= i) dp[i][j] = 0;
      else if (word[i] == word[j]){
        dp[i][j] = dp[i+1][j-1];
      } else {
        dp[i][j] = min(dp[i+1][j], dp[i][j-1]) + 1;
      }
    }
  }

  cout << dp[0][N-1] << ' ';
  rebuild(0, N-1, dp, word);
  cout << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}