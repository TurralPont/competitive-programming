#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

#define int long long

void solve(){
  string s; cin >> s;

  cout << (s[0]+s[1]+s[2] == s[3]+s[4]+s[5] ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}