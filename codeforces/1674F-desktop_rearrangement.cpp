#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N, M, Q; cin >> N >> M >> Q;

  vector<string> a(N);
  for (int i=0; i<N; ++i){
    cin >> a[i];
  }
  
  vector<int> colSum(M,0);
  int items=0;
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (a[i][j] == '*') ++items, ++colSum[j];
    }
  }

  int cols = items / N;
  int extra = items - cols*N;

  int izq=0, up=0;

  for (int j=0; j<cols; ++j){
    izq += colSum[j];
  }

  for (int i=0; i<extra; ++i){
    if (a[i][cols] == '*') ++up;
  }
  
  while (Q--){
    int x, y; cin >> x >> y;
    --x; --y;

    if (a[x][y] == '*'){
      items--;

      --extra;
      if (extra < 0){
        extra = N-1;
        cols--;

        izq -= colSum[cols] + (y < cols);
        up = colSum[cols] - (y == cols && x < N-1) - (a[N-1][cols] == '*');
      } else {
        if (y < cols){
          --izq;
        } else if (y == cols && x < extra){
          --up;
        }

        if (a[extra][cols] == '*'){
          --up;
        }
      }

      a[x][y] = '.';
      colSum[y]--;
    } else {
      items++;

      ++extra;
      if (extra == N){
        extra = 0;
        cols++;

        izq += colSum[cols-1] + (y < cols);
        up = 0;
      } else {
        if (y < cols){
          ++izq;
        } else if (y == cols && x < extra){
          ++up;
        }

        if (cols < M && a[extra-1][cols] == '*'){
          ++up;
        }
      }

      a[x][y] = '*';
      colSum[y]++;
    }

    cout << items - izq - up << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}

/*
*.*.*
*.***
*/