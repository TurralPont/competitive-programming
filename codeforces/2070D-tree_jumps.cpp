#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

const int MOD = 998244353;

void solve(){
  int N; cin >> N;

  vector<vector<int> > Grafo(N+1);
  for (int i=2; i<=N; ++i){
    int p; cin >> p;
    Grafo[p].push_back(i);
  }

  vector<int> d(N+1, -1); d[1] = 0;
  vector<int> n(N+1); n[0] = 1;
  queue<int> que; que.push(1);
  while(!que.empty()){
    int v = que.front(); que.pop();

    for (int u : Grafo[v]){
      if (d[u] == -1){
        d[u] = d[v] + 1;
        n[d[v]+1]++;

        que.push(u);
      }
    }
  }

  vector<int> dp(N+1); dp[N] = 0; // dp[i] = n[i] + dp[i+1]*(n[i]-1)
  for (int i=N-1; i>0; --i){
    if (n[i] == 0) {
      dp[i] = 0;
      continue;
    }

    dp[i] = (n[i] + (dp[i+1] * (n[i]-1)) % MOD) % MOD;
  }

  int res = dp[1] + 1;
  cout << res % MOD << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}