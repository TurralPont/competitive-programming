#include <iostream>
#include <vector>

using namespace std;

const int modF[4] = {-1, 0, 1, 0};
const int modC[4] = {0, 1, 0, -1};

void DFS(vector<vector<bool> > & maze, int i, int j){
  if (maze[i][j]) return;
  maze[i][j] = true;

  for (int k=0; k<4; k++){
    int ni = i+modF[k], nj = (j+modC[k])%720;
    if (nj == -1) nj = 719;
    if (ni >= 0 && ni < 42){
      DFS(maze, ni, nj);
    }
  }
}

void solve(){
  int N; cin >> N;
  vector<vector<bool> > maze(42, vector<bool>(720, false)); // false -> no se puede pasar (muro)
  // tratamos los muros como vertices ya visitados para ahorrar memoria.
  for (int i=0; i<N; i++){
    char tipo; 
    cin >> tipo;
    if (tipo == 'S'){
      int start, end, pos;
      cin >> start >> end >> pos;
      pos*=2; start*=2; end *= 2;
      for (int r=start; r<=end; r++){
        maze[r][pos] = true;
      }
    } else {
      int pos, start, end;
      cin >> pos >> start >> end;
      pos*=2; end = end*2+1;
      for (int theta=start*2; theta!=end; theta=(theta+1)%720){
        maze[pos][theta] = true;
      }
    }
  }

  DFS(maze, 0, 0);

  bool haySalida = false;
  for (int estado : maze[41]){
    if (estado) {
      haySalida = true;
      break;
    }
  }

  cout << (haySalida ? "YES\n" : "NO\n");
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}