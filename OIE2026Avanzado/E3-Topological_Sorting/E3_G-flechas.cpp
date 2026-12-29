#include <iostream>
#include <vector>
#include <string>
#include <utility>

using namespace std;

int getModI(char c){
  if (c == 'R' || c=='L'){
    return 0;
  } else if (c == 'U'){
    return -1;
  } else if (c == 'D'){
    return +1;
  }
}

int getModJ(char c){
  if (c == 'U' || c=='D'){
    return 0;
  } else if (c == 'L'){
    return -1;
  } else if (c == 'R'){
    return +1;
  }
}

bool DFS(int i, int j, vector<string> & flechas, vector<vector<int> > & visited, int & N) {
  visited[i][j] = -1;

  char dir = flechas[i][j];
  int modI = getModI(dir), modJ = getModJ(dir);
  int ni = i + modI, nj = j + modJ;

  while(ni >= 0 && nj >= 0 && ni < N && nj < N){
    if (visited[ni][nj] == 1) {
      if (flechas[ni][nj] == dir) break; // O(N^3) instead of O(N^2) without this line

      ni += modI; nj += modJ;
      continue;
    }

    if (visited[ni][nj] == -1 || DFS(ni, nj, flechas, visited, N)) return true;

    ni += modI; nj += modJ;
  }

  visited[i][j] = 1;
  return false;
}

void solve(){
  int N; cin >> N;

  vector<string> flechas(N);
  for (string & x : flechas) cin >> x;

  vector<vector<int> > visited(N, vector<int>(N, 0));
  bool sinCiclos = true;
  for (int i=0; i<N; ++i){
    for (int j=0; j<N; ++j){
      if (visited[i][j] == 0 && DFS(i, j, flechas, visited, N)) {
        cout << "IMPOSIBLE\n";
        return;
      }
    }
  }

  cout << "POSIBLE\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}