#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

void solve(){
  int N, K; cin >> N >> K;

  vector<bool> marked(N+1, false);
  for (int i=0; i<K; ++i){
    int a; cin >> a;
    marked[a] = true;
  }

  vector<vector<int> > G(N+1);
  for (int i=0; i<N-1; ++i){
    int u, v; cin >> u >> v;
    G[u].push_back(v);
    G[v].push_back(u);
  }

  vector<int> p(N+1, -1); p[1] = 1;
  vector<int> toposort; 
  queue<int> adyacentes; adyacentes.push(1);
  while (!adyacentes.empty()){
    int u = adyacentes.front(); adyacentes.pop();
    toposort.push_back(u);

    for (int v : G[u]){
      if (p[v] == -1){
        p[v] = u;
        adyacentes.push(v);
      }
    }
  }

  vector<int> mxD1(N+1), mxD1_H(N+1), mxD2(N+1); // H hijo (son)
  for (int i=N-1; i>=0; --i){
    int u = toposort[i];

    int res1 = (marked[u] ? 0 : -INF), h=-1, res2=-INF;
    for (int v : G[u]){
      if (v == p[u]) continue;

      int actual = mxD1[v]+1;
      if (actual >= res1) {
        res2 = res1;
        h = v;
        res1 = actual;
      } else if (actual > res2){
        res2 = actual;
      }
    }

    mxD1[u] = res1;
    mxD1_H[u] = h;
    mxD2[u] = res2;

  }

  for (int i=1; i<N; ++i){
    int u = toposort[i];

    int v = p[u];
    int up = (mxD1_H[v] == u ? mxD2[v] : mxD1[v]) + 1; // up

    if (up >= mxD1[u]){
      mxD1[u] = up;
      mxD1_H[u] = -1;
    } else if (up > mxD2[u]){
      mxD2[u] = up;
    }
  }

  int res = INF;
  for (int i=1; i<=N; ++i) res = min(res, mxD1[i]);
  cout << res << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
