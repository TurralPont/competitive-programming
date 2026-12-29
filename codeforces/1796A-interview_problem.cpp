#include <iostream>
#include <string>

using namespace std;

string p;

void solve(){
  int N; cin >> N;
  string stra; cin >> stra;

  cout << ((p.find(stra) != string::npos) ? "YES\n" : "NO\n");
  return;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  for (int i=1; i<200; ++i){
    if (i % 3 == 0) p.push_back('F');
    if (i % 5 == 0) p.push_back('B');
  }

  int T; cin >> T;
  while(T--) solve();
  return 0;
}