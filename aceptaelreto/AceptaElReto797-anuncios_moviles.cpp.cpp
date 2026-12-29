#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool solve(){
  int N, M; cin >> N >> M;
  if (N==0 && M==0) return false;

  vector<string> A(N), B(N);
  for (int i=0; i<N; ++i){
    string a, b; cin >> a >> b;
    A[i] = a;
    B[i] = b;
  }

  int moves=0, unos=0, optional=0;
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (A[i][j] == B[i][j]) continue;

      if (A[i][j] == '0') {
        unos--;
        moves++;
      } else if (A[i][j] == '1'){
        unos++;
      } else {
        if (B[i][j] == '1'){
          moves++;
        } else {
          unos++;
          optional++;
          moves++;
        }
      }
    }
  }

  if (unos < 0){
    cout << "IMPOSIBLE\n";
  } else { ;
    cout << moves + unos - min(unos, optional) << '\n';
  }
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}