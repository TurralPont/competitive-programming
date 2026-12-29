#include <iostream>

using namespace std;

// It can only be 0, 1 or 2

void solve(){
  int N; cin >> N;

  cout << (N%2 == 0 ? "Sakurako\n" : "Kosuke\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}