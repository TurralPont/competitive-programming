#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define pi pair<int,int>

const int modI[4] = {-1,0,1,0};
const int modJ[4] = {0,1,0,-1};

void DFS(vector<string> & Grafo, vector<vector<bool> > & visited, int i, int j){
  if (visited[i][j]) return;
  visited[i][j] = true;

  for (int k=0; k<4; ++k){
    int ni = i+modI[k], nj = j+modJ[k];

    if (ni >= 0 && nj >= 0 && ni < Grafo.size() && nj < Grafo[0].size() && Grafo[ni][nj] != '#'){
      DFS(Grafo, visited, ni, nj);
    }
  }
}

void solve(){
  int N, M; cin >> N >> M;

  bool unoBueno=false;

  vector<string> Carcel(N);
  for (string & str : Carcel) cin >> str;

  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (Carcel[i][j] == 'B'){
        for (int k=0; k<4; ++k){
          int ni = i+modI[k], nj = j+modJ[k];
      
          if (ni >= 0 && nj >= 0 && ni < N && nj < M && Carcel[ni][nj] != 'B'){
            if (Carcel[ni][nj] == 'G'){
              cout << "No\n";
              return;
            }
            
            Carcel[ni][nj] = '#';
          }
        }
      } 
    }
  }

  vector<vector<bool> > visited(N, vector<bool>(M, false));
  if (Carcel[N-1][M-1] == '.') DFS(Carcel, visited, N-1, M-1);

  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (Carcel[i][j] == 'G' && !visited[i][j]){
        cout << "No\n";
        return;
      } 
    }
  }

  cout << "Yes\n";
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}