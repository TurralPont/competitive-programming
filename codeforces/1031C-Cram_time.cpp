#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

#define int long long

void solve(){
  int a, b; cin >> a >> b;

  int ind = (-1 + sqrt(1 + 8*(a+b))) / 2; // no need for decimals
  int triang = ind * (ind+1) / 2;
  int dif = a+b - triang;

  if (a >= b){
    a -= dif;
  } else {
    b -= dif;
  }

  // a y b se pueden conseguir perfectos ahora

  vector<int> A, B;
  for (int i=ind; i>=1; --i){
    if (a >= i){
      a -= i;
      A.push_back(i);
    } else {
      B.push_back(i);
    }
  }
  
  cout << A.size() << '\n';
  for (int n : A) cout << n << ' '; cout << '\n';
  cout << B.size() << '\n';
  for (int n : B) cout << n << ' '; cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}