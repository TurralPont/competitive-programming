#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int MAX = 2e5;

// 1 2 3 6 12 24 48 ... <-- max true sequence (top limit)

// igual que Monedas (OIE)

// dp[i] = dp[i-1] + a[i] --> todos los numeros <= dp[i] son obtenibles

void solve(){
  int N; cin >> N;
  
  vector<int> a(N);
  for (int & x : a) cin >> x;
  sort(a.begin(), a.end());

  if (a.front() != 1){
    cout << "NO\n";
    return;
  }

  int sum = 1;
  for (int i = 1; i<N; ++i){
    if (sum < a[i]){
      cout << "NO\n";
      return;
    }

    sum += a[i];
  }

  cout << "YES\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}