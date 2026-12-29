#include <iostream>

using namespace std;

void solve(){
  int N; cin >> N;
  int a, b; cin >> a >> b;

  cout << (abs(a-b) % 2 == 0 ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}