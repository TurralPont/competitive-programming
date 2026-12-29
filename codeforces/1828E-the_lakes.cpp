#include <iostream>
#include <vector>

using namespace std;

const int modI[4] = {-1, 0, 1, 0};
const int modJ[4] = {0, 1, 0, -1};

int DFS(int i, int j, vector<vector<int> > & Grid, vector<vector<bool> > & visited, int N, int M){
  if (visited[i][j] || Grid[i][j] == 0) return 0;
  visited[i][j] = true;

  int res = Grid[i][j];
  for (int k=0; k<4; ++k){
    int ni = i + modI[k], nj = j + modJ[k];

    if (ni >= 0 && nj >= 0 && ni < N && nj < M){
      res += DFS(ni, nj, Grid, visited, N, M);
    }
  }

  return res;
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > Grid(N, vector<int>(M));
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      cin >> Grid[i][j];
    }
  }

  vector<vector<bool> > visited(N, vector<bool>(M, false));
  int mx = 0;
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (!visited[i][j]){
        mx = max(mx, DFS(i, j, Grid, visited, N, M));
      }
    }
  }

  cout << mx << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}