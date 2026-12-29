#include <iostream>
#include <string>

using namespace std;

bool checkTop(string & t, string & b, int i){
  return t[i] == '.' && t[i-1] == '.' && t[i+1] == '.' && b[i] == '.' && b[i-1] == 'x' && b[i+1] == 'x';
}

bool checkBott(string & t, string & b, int i){
  return b[i] == '.' && b[i-1] == '.' && b[i+1] == '.' && t[i] == '.' && t[i-1] == 'x' && t[i+1] == 'x';
}

void solve(){
  int N; cin >> N;

  string top, bott; cin >> top >> bott;
  int ans = 0;
  for (int i=1; i<N-1; ++i) ans += checkTop(top, bott, i) + checkBott(top, bott, i);

  cout << ans << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}