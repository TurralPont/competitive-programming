#include <iostream>

using namespace std;

void solve(){
  int N; cin >> N;

  if (N < 10){
    cout << N << '\n';
    return;
  } else if (N < 100){
    cout << N%10 << '\n';
    return;
  }
  
  int mn = 9;
  while(N > 0){
    mn = min(mn, N%10);
    N /= 10;
  }

  cout << mn << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}