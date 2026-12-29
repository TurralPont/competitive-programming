#include <iostream>

using namespace std;

#define int long long

int C(int n, int r){
  // C(n,m) = n! / (m! * (n-m)!) 
  // C(n, r) == C(n, n - r)
  if (r < 0 || r > n) return 0;
  if (r == 0 || r == n) return 1;
  if (r > n - r) r = n - r;

  int res = 1;
  for (int i = 1; i <= r; ++i) {
    res *= n - r + i;
    res /= i;
  }

  return res;
}

void solve(){
  int N, M; cin >> N >> M;

  cout << C(N, M) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}