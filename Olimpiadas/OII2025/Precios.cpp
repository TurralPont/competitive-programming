#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>

const int MOD = 1e9 + 7;

pi intersection(pi a, pi b){
  if (a < b){
    return pi(b.first, a.second);
  } else {
    return pi(a.first, b.second);
  }
}

int ways(pi prices){
  return max(prices.second - prices.first, 0);
}

void solve(){
  int N; cin >> N; 

  vector<int> p(N+1); p[1] = 1;
  for (int i=2; i<=N; ++i){
    cin >> p[i];
  }
  vector<pi> prices(N);

  int sum = 1;
  for (int i=0; i<N; ++i){
    int l, r; cin >> l >> r;
    prices[i] = pi(l,r);
    sum *= ways(pi(l,r)) % MOD;
  }
  sum %= MOD;

  int M; cin >> M;
  while(M--){
    int a, b, c, d; cin >> a >> b >> c >> d;

    int p1 = a, p2 = c;
    while(p1 != b && p2 != d){
      pi newPar = intersection(prices[p1], prices[p2]);
      prices[p1] = newPar; prices[p2] = newPar;

      sum *= ways(newPar) % MOD;

      p1 = p[p1]; p2 = p[p2];
    }

    cout << sum % MOD << '\n';
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}