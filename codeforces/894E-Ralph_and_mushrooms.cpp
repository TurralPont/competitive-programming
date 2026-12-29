#include <iostream>
#include <vector>
#include <algorithm>

using namespace std; // I liked this problem tbh

#define int long long
#define pi pair<int,int>
#define pii pair<pi, int>

const int INF = 1e9+1;

void dfs1(int x, vector<vector<int> > & G, vector<bool> & visited, vector<int> & order){
  if (visited[x]) return;
  visited[x] = true;

  for (int y : G[x]){
    dfs1(y, G, visited, order);
  }
  order.push_back(x);
}

void dfs2(int x, int K, vector<vector<int> > & F, vector<bool> & visited, vector<int> & SCC){
  if (visited[x]) return;

  visited[x] = true;
  SCC[x] = K;

  for (int y : F[x]){
    dfs2(y, K, F, visited, SCC);
  }
}

int dfs3(int x, vector<vector<pi> > & H, vector<int> & sumSCC, vector<int> & maxMush){
  if (maxMush[x] != -1) return maxMush[x];

  int res = 0;
  for (pi par : H[x]){
    int y = par.first, w=par.second;

    res = max(res, dfs3(y, H, sumSCC, maxMush) + w);
  }

  maxMush[x] = res + sumSCC[x];
  return maxMush[x];
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > G(N+1), F(N+1); // F = G^T
  vector<pii> edges(M);
  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;

    G[u].push_back(v);
    F[v].push_back(u);
    edges[i] = pii(pi(u,v), w);
  }
  int S; cin >> S;

  vector<bool> visited(N+1, false);
  vector<int> order;
  for (int i=1; i<=N; ++i){
    dfs1(i, G, visited, order);
  }

  vector<int> SCC(N+1);
  visited.assign(N+1, false);
  int K=0;
  for (int i=N-1; i>=0; --i){
    int x = order[i];

    if (!visited[x]){
      dfs2(x, K, F, visited, SCC);
      ++K;
    }
  }

  vector<int> sumSCC(K, 0);
  vector<vector<pi> > H(K); // yet another graph
  for (pii par : edges){
    int u = par.first.first, v = par.first.second, w = par.second;

    int a = SCC[u], b = SCC[v];
    if (a == b){
      int l=0, r=INF, mid;
      while (l+1 < r){
        mid = (l+r)/2;

        if (mid * (mid+1)/2 > w){
          r = mid;
        } else {
          l = mid;
        }
      }

      sumSCC[a] += (l+1)*w - l*(l+1)*(l+2)/6;
    } else {
      H[a].push_back(pi(b,w));
    }
  }

  vector<int> maxMush(K, -1);
  int res=dfs3(SCC[S], H, sumSCC, maxMush);
  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}