#include <iostream>
#include <string>

using namespace std;

void solve(){
  string a, b; cin >> a >> b;

  int pos=0;
  for (int i=b.size()-1; b[i] == '0' && i>=0; --i) pos++;

  int res=0;
  for (int i=a.size()-1-pos; a[i] == '0' && i>=0; --i) res++;

  cout << res << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}