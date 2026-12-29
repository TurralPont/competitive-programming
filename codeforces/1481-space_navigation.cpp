#include <iostream>
#include <string>

using namespace std;

#define int long long

void solve(){
  int x, y; cin >> x >> y;
  string moves; cin >> moves;

  int u=0, d=0, r=0, l=0;
  for (char c : moves){
    if (c=='U') ++u;
    else if (c=='D') ++d;
    else if (c=='R') ++r;
    else if (c=='L') ++l;
  }

  if (((x < 0 && l < -x) || (x>=0 && r < x)) || ((y < 0 && d < -y) || (y>=0 && u < y))){
    cout << "NO\n";
  } else {
    cout << "YES\n";
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}