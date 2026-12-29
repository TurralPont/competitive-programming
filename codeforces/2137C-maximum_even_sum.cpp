#include <iostream>

using namespace std;

#define int long long

// ak + b/k = 2n
/*
pi -> nop
pp -> b/k par
ii -> k impar
ip -> 

*/

void solve(){
  int a, b; cin >> a >> b;

  if (a % 2 == 0 && b % 2 == 1){
    cout << "-1\n";
    return;
  }
   if (a % 2 != 0 && b % 2 != 0){
    cout << a*b + 1 << '\n';
    return;
  }
  
  int res = -1;
  for (int i=1; i<=b; i <<= 1){
    if (b % i == 0 && (a*i + b/i) % 2 == 0){
      res = max(res, (a*i + b/i));
    }
    if (b % i == 0 && (a*(b/i) + i) % 2 == 0){
      res = max(res, (a*(b/i) + i));
    }
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}