#include <iostream>

using namespace std;

void solve(){
  int ox, oy, x, y; cin >> ox >> oy >> x >> y;

  int a = ox + y - oy - x;
  int b = y - oy;

  if (a < 0 || b < 0){
    cout << "-1\n";
  } else {
    cout << a + b << '\n';
  }
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}