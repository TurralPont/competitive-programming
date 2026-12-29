#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  map<string, bool> app;
  vector<string> a(N);
  for (int i=0; i<N; ++i){
    cin >> a[i];
    app[a[i]] = true;
  }

  for (int i=0; i<N; ++i){
    string s = a[i];

    bool ans = false;
    for (int k=1; k<s.size() && !ans; ++k){
      string fir = s.substr(0, k), sec = s.substr(k, s.size()-k);

      ans |= app[fir] && app[sec];
    }

    cout << ans;
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}