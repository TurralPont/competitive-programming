#include <iostream>
#include <string>

using namespace std;

void solve(){
  int S; cin >> S;
  string str; cin >> str;

  int moves = 0;
  char prev='0';
  for (int i=0; i<S; ++i){
    if (str[i] != prev) {
      moves++;
      prev = str[i];
    }
  }

  cout << moves << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}