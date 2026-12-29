#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

int DFS(int x, vector<vector<int> > & Graph, vector<int> & dp, vector<int> & next){
  if (dp[x] != -1) return dp[x];

  int res = -1;
  int nxt=-1;
  for (int y : Graph[x]){
    int nw = DFS(y, Graph, dp, next);

    if (nw > res){
      nxt = y;
      res = nw;
    }
  }

  if (res == -1) {
    dp[x] = -2;
    return -1;
  }

  dp[x] = res+1;
  next[x] = nxt;
  return res+1;
}

void solve(){
  int N, M; cin >> N >> M;
  int A = 1, B = N;

  vector<vector<int> > Graph(N+1);
  for (int i=0; i<M; ++i){
    int a, b; cin >> a >> b;

    Graph[a].push_back(b);
  }

  vector<int> dp(N+1, -1);
  dp[B] = 1;

  vector<int> next(N+1, -1);
  int res = DFS(A, Graph, dp, next);

  if (res < 0){
    cout << "IMPOSSIBLE\n";
    return;
  }

  cout << res << '\n';
  int i=A;
  while (i != -1){
    cout << i << ' ';
    i = next[i];
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}