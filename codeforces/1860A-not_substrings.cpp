#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  string str; cin >> str;
  if (str == "()"){
    cout << "NO\n";
    return;
  }

  bool alterna=true;
  for (int i=1; i<str.size(); ++i){
    if (str[i] == str[i-1]){
      alterna = false;
      break;
    }
  }

  cout << "YES\n";
  if (!alterna){
    for (int i=0; i<str.size(); ++i){
      cout << "()";
    }
  } else {
    for (int i=0; i<str.size(); ++i){
      cout << '(';
    }
    for (int i=0; i<str.size(); ++i){
      cout << ')';
    }
  }

  cout << '\n';
}

int main(){
  int T; cin >> T;
  while (T--) solve();
  return 0;
}