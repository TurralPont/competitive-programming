#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int N, M; cin >> N >> M;
  if (N==0) return false;

  vector<int> cartas(N);
  for (int & x : cartas) cin >> x;

  int extra=0;
  int j=1;
  for (int i=0; i<N; ++i){
    if (j > M){
      j = 1; extra++;
      continue;
    }

    if (cartas[i] == j){
      ++extra;
    } else {
      ++j;
    }
  }

  cout << extra << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}