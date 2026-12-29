#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N, M; cin >> N >> M;

  vector<string> Grid(N);
  for (int i=0; i<N; ++i){
    cin >> Grid[i];
  }

  bool up=true;
  for (int i=0; i+1 <M; ++i){
    up &= Grid[0][i] == Grid[0][i+1];
  }
  bool down=true;
  for (int i=0; i+1 <M; ++i){
    down &= Grid[N-1][i] == Grid[N-1][i+1];
  }
  bool left=true;
  for (int i=0; i+1 <N; ++i){
    left &= Grid[i][0] == Grid[i+1][0];
  }
  bool right=true;
  for (int i=0; i+1 <N; ++i){
    right &= Grid[i][M-1] == Grid[i+1][M-1];
  }

  cout << ((up && down && Grid[0][0] != Grid[N-1][0]) || (left && right && Grid[0][0] != Grid[0][M-1]) ? "NO\n" : "YES\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}