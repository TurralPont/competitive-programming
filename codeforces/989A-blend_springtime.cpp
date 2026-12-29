#include <iostream>
#include <string>

using namespace std;

void solve(){
  string str; cin >> str;
  for (int i=1; i<str.size()-1; ++i){
    if (str[i-1] == '.' || str[i] == '.' || str[i+1] == '.') continue;

    if (str[i-1] != str[i] && str[i] != str[i+1] && str[i-1] != str[i+1]){
      cout << "Yes\n";
      return;
    }
  }

  cout << "No\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}