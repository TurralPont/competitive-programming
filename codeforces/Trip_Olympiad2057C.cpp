#include <iostream>

using namespace std;

// Vi la solucion, la entendi a medias

void solve(){
  int L, R; cin >> L >> R;

  int k = 31 - __builtin_clz(L ^ R);

  int a =  L | ((1 << k) - 1), b = a+1, c = (a==L? R : L);
  cout << k << '\n';
  cout << a << ' ' << b << ' ' << c << '\n';
}

// Algun dia lo entendere :(

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}