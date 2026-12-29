#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
  int N, K; cin >> N >> K;

  vector<pi> limits(2*N);
  for (int i=0; i<N; ++i){
    int a; cin >> a;
    limits[i] = pi(a, 0);
  }

  for (int i=0; i<N; ++i){
    int b; cin >> b;
    limits[N+i] = pi(b, 1);
  }

  sort(limits.begin(), limits.end());

  int res = 0;
  int a=0, b=0;
  int i=0;
  while (i < 2*N){
    int ix = limits[i].first;

    if (a <= K) {
      res = max(res, ix * (N-b));
    }
    
    while (i < 2*N) {
      int ix2 = limits[i].first;
      int typ = limits[i].second;

      if (ix != ix2) {
        break;
      }

      if (typ == 1){
        --a;
        ++b;
      } else {
        ++a;
      }
      ++i;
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