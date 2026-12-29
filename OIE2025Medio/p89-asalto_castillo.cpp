#include <iostream>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  int res = 1, indv= N == 1;
  for (int i=2; i*i <= N; ++i){
    if (N % i == 0) {
      ++res;
      if (i * i == N) ++indv;
    }
  }

  cout << res * 2 - indv << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}