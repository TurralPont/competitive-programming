#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool checkHorizontal(int row, int N, int M, vector<string> Matrix){
  bool res = true;
  for (int i=0; i<M && res; ++i) res &= Matrix[row][i] == 'A';
  return res;
}

bool checkVertical(int column, int & N, int & M, vector<string> & Matrix){
  bool res = true;
  for (int i=0; i<N && res; ++i) res &= Matrix[i][column] == 'A';
  return res;
}

bool checkOneRow(int row, int & N, int & M, vector<string> & Matrix){
  for (int i=0; i<M; ++i) {
    if(Matrix[row][i] == 'A') return true;
  }

  return false;
}

bool checkOneColumn(int column, int & N, int & M, vector<string> & Matrix){
  for (int i=0; i<N; ++i) {
    if(Matrix[i][column] == 'A') return true;
  }

  return false;
}

void solve(){
  int N, M; cin >> N >> M;

  vector<string> World(N);
  for (string & str : World) cin >> str;

  bool all = true;
  for (int i=0; i<N && all; ++i) all &= checkHorizontal(i, N, M, World);
  if (all){
    cout << "0\n";
    return;
  }

  if (checkHorizontal(0, N, M, World) || checkHorizontal(N-1, N, M, World) || checkVertical(0, N, M, World) || checkVertical(M-1, N, M, World)){
    cout << "1\n";
    return;
  }

  if (World[0][M-1] == 'A' || World[0][0] == 'A' || World[N-1][0] == 'A' || World[N-1][M-1] == 'A'){
    cout << "2\n";
    return;
  }

  bool linea = false;
  for (int i=1; i<N-1; ++i) linea |= checkHorizontal(i, N, M, World);
  for (int i=1; i<M-1; ++i) linea |= checkVertical(i, N, M, World);

  if (linea){
    cout << "2\n";
    return;
  }

  if (checkOneColumn(0, N, M, World) || checkOneColumn(M-1, N, M, World) || checkOneRow(0, N, M, World) || checkOneRow(N-1, N, M, World)){
    cout << "3\n";
    return;
  }

  int one = false;
  for (int i=1; i<N-1; ++i) one |= checkOneRow(i, N, M, World);
  for (int i=1; i<M-1; ++i) one |= checkOneColumn(i, N, M, World);

  cout << (one ? "4\n" : "MORTAL\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}