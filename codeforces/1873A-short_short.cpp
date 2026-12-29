#include <iostream>
#include <string>

using namespace std;

void solve() {
  string s; cin >> s;

  if (s[0] == 'a' || s[1] == 'b' || s[2] == 'c'){
    cout << "YES\n";
  } else {
    cout << "NO\n";
  }
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
