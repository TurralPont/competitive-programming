#include <iostream>
#include <vector>
#include <string>

using namespace std; 

/*
Nos damos cuenta de que da igual el orden de movimientos,
ademas, los cuadrados mas arriba a la izquierda negros habrá que cambiarlos
si o si, porque no hay otro negro por encima de ellos.
*/

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > Rectangle(N, vector<int>(M));
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      cin >> Rectangle[i][j];
    }
  }

  int res = 0;
  vector<int> flipped(M, 0); // la columna

  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      int act = Rectangle[i][j] ^ flipped[j]; // si es true, cambia

      if (act == 1){
        ++res;
        for (int k=j; k<M; ++k){
          flipped[k] ^= 1;
        }
      }
    }
  }

  cout << res << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}