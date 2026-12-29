#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 998244353;

void solve(){
  int N; cin >> N;

  vector<int> potTen(N); potTen[0] = 1;
  for (int i=1; i<N; ++i){
    potTen[i] = (potTen[i-1] * 10) % MOD;
  }

  for (int i=1; i<N; ++i){
    int resSize = N-i; 
    int ways = max(0LL, N-i+1-2);

    int prod = potTen[resSize-1] * (180 + 81*ways) % MOD; // in sides // (18 * 10^rS) + (w * 81 * 10^(rs-1)) = 10^(rs-1) * (18*10 + 81w)

    cout << prod << ' ';
  }

  cout << "10\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}

/*
prod = 2 * 10 * 9 * potTen[resSize-1] % MOD; // in sides
prod += ways * 10 * 9 * 9 * potTen[resSize-2] % MOD // middle
*/