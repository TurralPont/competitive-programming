#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;
  string s; cin >> s;

  int l=0;
  while (l < N && s[l] == 'W') ++l;
  int r=N-1;
  while (r >= 0 && s[r] == 'W') --r;

  cout << max(0LL, r-l+1) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}