#include <iostream>

using namespace std;

void solve(){
  int a, b, c; cin >> a >> b >> c;

  if ((a+c)%2 == 0 && (a+c) / 2 % b == 0){
    cout << "YES\n";
  } else if ((b - (c - b)) % a == 0 && (b - (c - b)) > 0){
    cout << "YES\n";
  } else if ((b + (b - a)) % c == 0 && (b + (b - a)) > 0){
    cout << "YES\n";
  } else {
    cout << "NO\n";
  }
}

int main(){
  int T; cin >> T;
  while (T--) solve();
  return 0;
}