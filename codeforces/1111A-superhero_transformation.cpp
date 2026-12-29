#include <iostream>
#include <string>
#include <set>

using namespace std;

bool isVocal(char c){
  return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

void solve(){
  string a, b; cin >> a >> b;

  if (a.size() != b.size()){
    cout << "NO\n";
    return;
  }

  for (int i=0; i<a.size(); ++i){
    if (isVocal(a[i]) != isVocal(b[i])){
      cout << "NO\n";
      return;
    }
  }

  cout << "YES\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  
  solve();
  return 0;
}