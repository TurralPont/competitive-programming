#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>

int n(int x, int N){
  return (x > N ? x-N : N+x);
}

int f(int x, char c, int N){
  return (c == '-' ? n(x,N) : x);
}

void dfs1(int u, vector<vector<int> > & G, vector<bool> & visited, vector<int> & order){
  if (visited[u]) return;
  visited[u] = true;

  for (int v : G[u]){
    dfs1(v, G, visited, order);
  }
  order.push_back(u);
}

void dfs2(int u, int K, vector<vector<int> > & H, vector<int> & SCC){
  if (SCC[u] != -1) return;
  SCC[u] = K;

  for (int v : H[u]){
    dfs2(v, K, H, SCC);
  }
}

void solve(){
  int N, M; cin >> M >> N;
  int N2 = N*2;

  vector<pi> edges(2*M);
  vector<vector<int> > G(N2+1), H(N2+1);
  for (int i=0; i<M; ++i){
    char c1, c2; int a, b;
    cin >> c1 >> a >> c2 >> b;
    a = f(a, c1, N), b = f(b, c2, N);

    int u1 = n(a, N), v1 = b;
    int u2 = n(b, N), v2 = a;

    edges[2*i] = pi(u1, v1);
    edges[2*i+1] = pi(u2, v2);

    G[u1].push_back(v1);
    G[u2].push_back(v2);

    H[v1].push_back(u1);
    H[v2].push_back(u2);
  }

  vector<bool> visited(N2+1, false);
  vector<int> order;
  for (int i=1; i<=N2; ++i){
    dfs1(i, G, visited, order);
  }

  vector<int> SCC(N2+1, -1);
  int K=0;
  for (int i=N2-1; i>=0; --i){
    int x = order[i];
    if (SCC[x] != -1) continue;

    dfs2(x, K, H, SCC);
    ++K;
  }

  vector<vector<int> > DAG(K);
  vector<int> inEdge(K,0);
  for (pi par : edges){
    int u = SCC[par.first], v = SCC[par.second];

    if (u != v){
      DAG[u].push_back(v);
      inEdge[v]++;
    }
  }

  vector<int> topoSort(K);
  queue<int> sources;
  for (int i=0; i<K; ++i){
    if (inEdge[i] == 0) sources.push(i);
  } 

  int ix=0;
  while (!sources.empty()){
    int u = sources.front(); sources.pop();

    topoSort[u] = ix; ++ix;

    for (int v : DAG[u]){
      inEdge[v]--;

      if (inEdge[v] == 0){
        sources.push(v);
      }
    }
  }

  vector<bool> res(N);
  for (int i=1; i<=N; ++i){
    int a = i, b = n(i, N);
    int c1 = SCC[a], c2 = SCC[b]; // component 1,2

    if (c1 == c2){
      cout << "IMPOSSIBLE\n";
      return;
    }

    res[i-1] = (topoSort[c1] > topoSort[c2]);
  }

  for (bool ans : res) cout << (ans ? '+' : '-') << ' ';
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}
