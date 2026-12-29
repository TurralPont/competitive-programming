#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;
  string type; cin >> type;

  vector<bool> hasWon(N, false);
  vector<vector<char> > res(N, vector<char>(N));
  for (int i=0; i<N; ++i){
    res[i][i] = 'X';
    for (int j=i+1; j<N; ++j){
      if (type[i] == '1' || type[j] == '1'){
        res[i][j] = res[j][i] = '=';
      } else {
        if (!hasWon[i]){
          res[i][j] = '+';
          res[j][i] = '-';
          hasWon[i] = true;
        } else {
          res[i][j] = '-';
          res[j][i] = '+';
          hasWon[j] = true;
        }
      }
    }
  }

  for (int i=0; i<N; ++i){
    if (type[i] == '2' && !hasWon[i]){
      cout << "NO\n";
      return;
    }
  }
  
  cout << "YES\n";
  for (int i=0; i<N; ++i){
    for (int j=0; j<N; ++j){
      cout << res[i][j];
    }
    cout << '\n';
  }
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}