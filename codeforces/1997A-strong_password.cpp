#include <iostream>
#include <string>
#include <stack>

using namespace std;

void solve(){
  string a; cin >> a;

  int pos=0;
  while(pos+1 < a.size()){
    if (a[pos] == a[pos+1]){
      break;
    }
    ++pos;
  }

  for (int i=0; i<(int)a.size(); ++i){
    cout << a[i];
    if (i == pos) cout << (a[i] == 'a' ? 'w' : 'a');
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}