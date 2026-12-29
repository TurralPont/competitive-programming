#include <iostream>
#include <vector>

using namespace std; // could be done in O(1) with math but i don't care much

void solve(){
  int N, K; cin >> N >> K;

  if (K==0){
    cout << 0 << '\n';
    return;
  }

  for (int i=1; i <= 2*N-1; ++i){
    K -= N - i/2;
    if (K <= 0){
      cout << i << '\n';
      return;
    }
  }
  cout << 2*N-1 << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}