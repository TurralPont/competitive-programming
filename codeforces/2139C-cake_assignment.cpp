#include <iostream>
#include <stack>

using namespace std;

#define int long long

int getInv(int n){
  return (n == 1 ? 2 : 1);
}

void solve(){
  int K, X; cin >> K >> X;

  int pot2k = (1LL<<K);
  int total = pot2k * 2;
  if (pot2k == X){
    cout << "0\n\n";
    return;
  }

  bool inv=false;
  if (X > pot2k){
    X = total-X;
    inv = true;
  }

  stack<int> res;
  int actual = X;
  while(actual != pot2k){
    if (actual > pot2k){
      actual = 2*actual - total;
      res.push(2);
    } else {
      actual = 2*actual;
      res.push(1);
    }
  }

  cout << res.size() << '\n';
  while (!res.empty()){
    int n = res.top(); res.pop();
    cout << (inv ? getInv(n) : n) << ' ';
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
