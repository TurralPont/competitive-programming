#include <iostream>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;
  string str; cin >> str;

  int answers=0;
  for (int i=N-1; i>=0; --i){
    if (str[i] == 'A') answers++;
    else answers--;

    if (answers < 0){
      cout << "NO\n";
      return;
    }
  }

  cout << "YES\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}