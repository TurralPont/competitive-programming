#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>
#define pii pair<int, pi>

const int INF = 1e9;

const int modF[4] = {-1, 0, 1, 0};
const int modC[4] = {0, 1, 0, -1};

void findPath( vector<vector<int> > prev, int i, int j){
  if (prev[i][j] == -1){
    cout << i << ' ' << j << '\n';
    return;
  }

  int ni = i + modF[prev[i][j]], nj = j + modC[prev[i][j]];
  findPath(prev, ni, nj);
  cout << i << ' ' << j << '\n';
}

int main(){
  int N, M; cin >> N >> M;
  vector<vector<int> > Tablero(N, vector<int>(M));

  int startRow, startCol, endRow, endCol;
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      int num; 

      if (cin >> num){
        Tablero[i][j] = num;
      } else {
        cin.clear();
        char c; cin >> c;
        Tablero[i][j] = 0;
        if (c == 'A'){
          startRow = i; startCol = j;
        } else {
          endRow = i; endCol = j;
        }
      }
    }
  }

  vector<vector<int> > dist(N, vector<int>(M, INF));
  dist[startRow][startCol] = 0;

  vector<vector<int> > prev(N, vector<int>(M, -1));

  priority_queue<pii, vector<pii>, greater<pii> > pq;
  pq.push(pii(0, pi(startRow, startCol)));

  while(!pq.empty()){
    int coste = pq.top().first;
    int x = pq.top().second.first, y = pq.top().second.second;
    pq.pop();

    if (dist[x][y] < coste) continue;

    for (int i=0; i<4; ++i){
      int nx = x + modF[i], ny = y + modC[i];

      if (nx > 0 && ny > 0 && nx < N && ny < M){
        int w = Tablero[nx][ny];
        if (w == -1) continue;

        if (coste + w < dist[nx][ny]){
          dist[nx][ny] = coste + w;
          prev[nx][ny] = (i + 2) % 4; 

          pq.push(pii(coste + w, pi(nx, ny)));
        }
      }
    }
  }

  findPath(prev, endRow, endCol);
  return 0;
}

/*
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      cout << Tablero[i][j] << ' ';
    }
    cout << '\n';
  }
*/