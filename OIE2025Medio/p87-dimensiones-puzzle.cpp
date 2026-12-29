#include <iostream>
#include <cmath>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N == 0) return false;

  for (int i=sqrt(N); i>=1; --i){
    if (N % i == 0){
      cout << N / i << '\n';
      break;
    }
  }

  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}