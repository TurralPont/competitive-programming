#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct Pos
{
  int x, y, p;

  Pos(int _x=0, int _y=0, int _p=0) : x(_x), y(_y), p(_p) {};
};

const int INF = 1e9;

// moves[i][j] = para un cubo en la posicion i, si se mueve hacia j {U, R, D, L} posicion en la que queda
// vista de frente desde abajo para indicaciones 
const int moves[6][4] = {
  {4, 1, 5, 3}, // azul abajo   0
  {1, 2, 1, 0}, // azul izq     1
  {5, 3, 4, 1}, // azul arriba  2
  {3, 0, 3, 2}, // azul dcha    3
  {2, 4, 0, 4}, // azul frente  4
  {0, 5, 2, 5}  // azul detras  5
};

const int modI[4] = {-1, 0, 1, 0};
const int modJ[4] = {0, 1, 0, -1};

bool solve(){
  int N, M; cin >> M >> N;
  if (N==0 && M==0) return false;
  cin.ignore();

  vector<string> Map(2*N+1);
  for (string & str : Map) getline(cin, str);

  int iO, jO, iD, jD;
  for (int i=1; i<2*N+1; i+=2){
    for (int j=1; j<2*M+1; j+=2){
      if (Map[i][j] == 'O'){
        iO=i; jO=j;
      } else if (Map[i][j] == 'D'){
        iD=i; jD=j;
      }
    }
  }

  vector<vector<vector<int> > > dist(N, vector<vector<int> >(M, vector<int>(6, INF))); 
  dist[iO/2][jO/2][0] = 0;
  queue<Pos> adyc; adyc.push(Pos(iO, jO, 0));
  while(!adyc.empty()){
    Pos actual = adyc.front(); adyc.pop();

    int i=actual.x, j=actual.y, p=actual.p;

    for (int k=0; k<4; ++k){
      int ni = i + modI[k], nj = j + modJ[k];

      if (Map[ni][nj] == ' '){
        ni += modI[k]; nj += modJ[k];

        int nP = moves[p][k];

        if (dist[ni/2][nj/2][nP] == INF){
          dist[ni/2][nj/2][nP] = dist[i/2][j/2][p] + 1;
          adyc.push(Pos(ni, nj, nP));
        }
      }
    }
  }

  int minMoves = INF;
  for (int d : dist[iD/2][jD/2]) minMoves = min(minMoves, d);
  int Qbo = dist[iD/2][jD/2][0];

  if (minMoves == INF){
    cout << "IMPOSIBLE IMPOSIBLE\n";
  } else if (Qbo == INF){
    cout << minMoves << " IMPOSIBLE\n";
  } else {
    cout << minMoves << ' ' << Qbo << '\n';
  }

  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  
  while(solve());
  return 0;
}