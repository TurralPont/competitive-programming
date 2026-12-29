#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e9+1;

void solve(){
  int N; cin >> N;

  bool possible=false;
  int prev = INF;
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    if (x >= prev){
      possible = true;
    }

    prev = x;
  }

  cout << (possible ? "YES\n" : "NO\n");
}

signed main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}