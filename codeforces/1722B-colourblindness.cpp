#include <iostream>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;
  string a, b; cin >> a >> b;  

  for (int i=0; i<N; ++i){
    if ((a[i] == 'R' || b[i] == 'R') && a[i] != b[i]){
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