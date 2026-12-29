#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9+7;

int DFS_ways(int u, vector<vector<int> > & Graph, vector<int> & dp){
  if (dp[u] != -1) return dp[u];
  dp[u] = 0;

  for (int v : Graph[u]){
    dp[u] = (dp[u] + DFS_ways(v, Graph, dp)) % MOD;
  }

  return dp[u];
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > Graph(N+1);
  for (int i=0; i<M; ++i){
    int a, b; cin >> a >> b;

    Graph[a].push_back(b);
  }

  vector<int> dp(N+1, -1);
  dp[N] = 1;
  
  cout << DFS_ways(1, Graph, dp) << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}