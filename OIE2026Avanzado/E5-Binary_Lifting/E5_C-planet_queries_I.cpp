#include <iostream>
#include <vector>

using namespace std;

int log2_floor(int n){
  return 31 - __builtin_clz(n);
}

int log2_ceil(int n){
  return log2_floor(n) + (__builtin_popcount(n) != 1);
}

int dfs(int x, int p, int & K, vector<int> & G, vector<int> & loopSize, vector<int> & disc, vector<int> & visited){
  if (visited[x] == 1) return -1;

  if (visited[x] == -1){
    int d = disc[p] - disc[x] + 1;
    loopSize[x] = d;

    return (p != x ? d : -1);
  }
  visited[x] = -1;

  disc[x] = K; ++K;

  int res = dfs(G[x], x, K, G, loopSize, disc, visited);
  if (loopSize[x] == -1){
    loopSize[x] = res;
  } else {
    res = -1;
  }

  visited[x] = 1;
  return res;
}

void solve(){
  int N, Q; cin >> N >> Q;

  int lg2_N = log2_ceil(N);
  vector<vector<int> > p(N+1, vector<int>(lg2_N+1, -1));

  vector<int> G(N+1);
  for (int i=1; i<=N; ++i){
    int x; cin >> x;
    p[i][0] = x;
    G[i] = x;
  }
  
  for (int k=1; k<=lg2_N; ++k){
    for (int i=1; i<=N; ++i){
      p[i][k] = p[p[i][k-1]][k-1];
    }
  }

  vector<int> loopSize(N+1, -1), disc(N+1, -1), visited(N+1, 0);
  int id = 0;
  for (int i=1; i<=N; ++i){
    dfs(i, -1, id, G, loopSize, disc, visited);
  }

  while (Q--){
    int x, k; cin >> x >> k;

    if (loopSize[x] != -1) k %= loopSize[x];
    while (k > 0){
      int lgk = min(log2_floor(k), lg2_N);
      
      k -= (1 << lgk);
      x = p[x][lgk];
      if (loopSize[x] != -1) k %= loopSize[x];
    }

    cout << x << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}