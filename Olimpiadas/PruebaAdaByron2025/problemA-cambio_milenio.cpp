#include <iostream>

using namespace std;

int milenio(int a){
  return (a / 1000 - (a%1000 == 0));
}

void solve(){
  int a, b; cin >> a >> b;
  cout << (milenio(a) < milenio(b) ? "SI\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}