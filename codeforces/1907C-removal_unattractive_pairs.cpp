#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;
  string str; cin >> str;

  vector<int> apps(26, 0);
  int posMx = -1;
  for (char c : str){
    apps[c-'a']++;
    if (apps[c-'a'] > N/2) posMx = c-'a';
  }

  int times = (posMx == -1 ? 0 : apps[posMx]);

  cout << (times <= N/2 ? N%2 != 0 : 2*times - N) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}