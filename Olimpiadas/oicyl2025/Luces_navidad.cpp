#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

#define pi pair<int,int>

const int modI[4] = {-1, 0, 1, 0};
const int modJ[4] = {0, 1, 0, -1};

void DFS(int I, int J, const vector<vector<bool> > & Grafo, vector<vector<bool> > & visited){
  queue<pi> adyacentes;
  adyacentes.push(pi(I,J));

  while(!adyacentes.empty()){
    int i = adyacentes.front().first, j = adyacentes.front().second;
    adyacentes.pop();

    if (visited[i][j]) continue;
    visited[i][j] = true;

    for (int k=0; k<4; ++k){
      int ni = i+modI[k], nj = j+modJ[k];
  
      if (ni >= 0 && nj >= 0 && ni < Grafo.size() && nj < Grafo[0].size() && !visited[ni][nj] && (Grafo[ni][nj] == Grafo[i][j])){
        adyacentes.push(pi(ni, nj));
      }
    }
  }
}

void solve(){
  int N, M; cin >> N >> M;
  
  vector<vector<bool> > Luces(N, vector<bool>(M));
  for (int i=0; i<N; ++i){
    string linea; cin >>linea;
    for (int j=0; j<M; ++j){
      if (linea[j] == 'A') Luces[i][j] = true;
      else Luces[i][j] = false;
    }
  }

  vector<vector<bool> > visited(N, vector<bool>(M, false));
  int componentes = 0;
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (!visited[i][j]){
        componentes++;
        DFS(i, j, Luces, visited);
      }
    }
  }

  cout << (N*M - componentes) + (componentes <= 2 ? 0 : componentes-1)<< '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}