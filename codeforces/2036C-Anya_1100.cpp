#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

bool checkApp(string & s, int p, int N){
  for (int i=p; i>=p-3; --i){
    if (i < 0 || i + 3 >= N) continue;

    if (s.substr(i, 4) == "1100") return true;
  }

  return false;
}

void solve(){
  string s; cin >> s;
  int N = s.size();

  int count = 0;
  for (int i=0; i+3<N; ++i){ // "1100" is short so we do it quickly anyway
    if (s.substr(i, 4) == "1100") ++count;
  }

  int Q; cin >> Q;
  while(Q--){
    int pos; char c;
    cin >> pos >> c;
    --pos;

    if (s[pos] == c) {
      cout << (count ? "YES\n" : "NO\n");
      continue;
    }

    if (checkApp(s, pos, N)) --count;
    s[pos] = c;
    if (checkApp(s, pos, N)) ++count;

    cout << (count ? "YES\n" : "NO\n");
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}