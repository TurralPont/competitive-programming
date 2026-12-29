#include <iostream>
#include <string>

using namespace std;

void solve(){
  string s, t; cin >> s >> t;

  int ixT=0;
  for (int i=0; i<s.size(); ++i){
    if (ixT == t.size()) break;

    if (s[i] == '?'){
      s[i] = t[ixT];
      ++ixT;
    } else if (t[ixT] == s[i]){
      ++ixT;
    } 
  }

  if (ixT == t.size()){
    cout << "YES\n";
    for (char c : s){
      cout << (c == '?' ? 'x' : c);
    }
    cout << '\n';
  } else {
    cout << "NO\n";
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}