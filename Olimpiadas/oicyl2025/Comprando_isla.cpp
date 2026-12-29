#include <iostream>
#include <vector>

using namespace std;

const int modI[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
const int modJ[8] = {0, 1, 1, 1, 0, -1, -1, -1};

int DFS(int i, int j, vector<vector<bool> > & Grafo){
  if (!Grafo[i][j]) return 0;
  Grafo[i][j] = false;

  int actual = 1;
  for (int k=0; k<8; ++k){
    int ni = i + modI[k], nj = j + modJ[k];

    if (ni >= 0 && nj >= 0 && ni < Grafo.size() && nj < Grafo[0].size() && Grafo[ni][nj]){
      actual += DFS(ni, nj, Grafo);
    }
  }
  return actual;
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<bool> > Islas(N, vector<bool>(M));
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      int casilla; cin >> casilla;
      Islas[i][j] = (bool)casilla;
    }
  }

  int maxComponente = 0;
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (Islas[i][j]){
        maxComponente = max(maxComponente, DFS(i, j, Islas));
      }
    }
  }

  cout << maxComponente << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  
  solve();
  return 0;
}