#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int u, v; cin >> u >> v;

  if(u > v){
    cout << "NO\n";
    return;
  }

  int countU=0, countV=0;
  for(int i=0; i<31; ++i){
    int pos = (1 << i);
    bool bit1 = v & pos, bit2 = u & pos;

    if(bit1) countV++;
    if(bit2) countU++;

    if(countV > countU) {
      cout << "NO\n";
      return;
    }
  }

  cout << "YES\n";
}

// 110
// 011

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}