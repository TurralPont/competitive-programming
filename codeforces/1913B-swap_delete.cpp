#include <iostream>
#include <string>

using namespace std;

void solve(){
  string s; cin >> s;
  int zero=0, one=0;
  for (char c : s){
    if (c == '1') one++;
    else zero++;
  }

  for (int i = 0; i<s.size(); ++i){
    char c = s[i];
    if (c == '1') {
      if (zero == 0) {
        break;
      }
      zero--;
    }
    else {
      if (one == 0) {
        break;
      }
      one--;
    }
  }

  cout << one + zero << '\n';
}

int main(){
  int T; cin >> T;
  while (T--) solve();
  return 0;
}