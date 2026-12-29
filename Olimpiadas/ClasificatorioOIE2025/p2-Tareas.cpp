#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

#define pi pair<int,int>

const int INF = 3e18;

void solve(){
  int N; cin >> N;

  vector<pi> acts(N);
  for (int i=0; i<N; ++i){
    int a, b; cin >> a >> b;
    acts[i] = pi(b,a);
  }
  
  vector<int> dp(N+1, INF); dp[0] = 0;
  for (int i=0; i<N; ++i){
    int start = acts[i].first, t = acts[i].second;
    for (int j=N; j>0; --j){
      if (dp[j-1] <= start){
        dp[j] = min(dp[j], dp[j-1] + t);
      }
    }
  }

  int res = 0;
  for (int i=N; i>=0; --i){
    if (dp[i] != INF) {
      res = i; 
      break;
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