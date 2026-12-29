#include <iostream>

using namespace std;

#define int long long

const int numDivs = 4;
const int divs[numDivs] = {2,3,5,7};

int countUpTo(int num){
  int res = num;

  for (int i=1; i < (1 << numDivs); ++i){ // todas las combinaciones de los primos y dividimos
    int mult = (__builtin_popcount(i) % 2 != 0 ? -1 : 1); // ley de inclusion - exclusion

    int prod=1;
    for (int j=0; j<numDivs; ++j){
      if (i & (1 << j)){
        prod *= divs[j];
      }
    }
    res += mult*(num / prod);
  }

  return res;
} 

void solve(){
  int l, r; cin >> l >> r;

  cout << countUpTo(r) - countUpTo(l-1) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}