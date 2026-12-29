#include <iostream>

using namespace std;

void solve(){
  int N, K; cin >> N >> K;

  if (N==1){
    cout << K << '\n';
    return;
  }

  int p2 = (1 << (31 - __builtin_clz(K))) - 1;

  cout << p2 << ' ' << K - p2;
  for (int i=2; i<N; ++i){
    cout << " 0";
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}