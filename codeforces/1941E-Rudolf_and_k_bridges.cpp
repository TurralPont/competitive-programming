#include <iostream>
#include <vector>
#include <set>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
  int N, M, K, D; cin >> N >> M >> K >> D;

  vector<vector<int> > River(N, vector<int>(M));
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      cin >> River[i][j];
    }
  }

  vector<int> bridgeCost(N);
  for (int i=0; i<N; ++i){
    vector<int> dp(M, INF); dp[M-1] = 1;
    multiset<int> dpNext; dpNext.insert(1);

    for (int j=M-2; j>=0; --j){
      if (j+D+2 < M){
        dpNext.extract(dp[j+D+2]); // C++17
      }

      int res = *dpNext.begin() + River[i][j]+1;
      dp[j] = res;
      dpNext.insert(res);
    }

    bridgeCost[i] = dp[0];
  }

  int actual=0;
  for (int i=0; i<K; ++i){
    actual+=bridgeCost[i];
  }

  int res = actual;
  for (int i=K; i<N; ++i){
    actual -= bridgeCost[i-K];
    actual += bridgeCost[i];

    res = min(res, actual);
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