#include <iostream>
#include <vector>
#include <set>
#include <queue>

using namespace std;

#define pi pair<int,int>

const int INF = 1e9;

int n(int x, int N){
  return (x >= N ? x-N : x+N);
}

void addTerm(int a, int b, int N, vector<vector<int> > & G, vector<vector<int> > & H, set<pi> & edges){
  int u1 = n(a, N), v1 = b;
  int u2 = n(b, N), v2 = a;

  if (!edges.count(pi(u1, v1))){
    edges.insert(pi(u1, v1));

    G[u1].push_back(v1);
    H[v1].push_back(u1);
  }
  if (!edges.count(pi(u2, v2))){
    edges.insert(pi(u2, v2));

    G[u2].push_back(v2);
    H[v2].push_back(u2);
  }
}

void addXOR(int a, int b, int N, vector<vector<int> > & G, vector<vector<int> > & H, set<pi> & edges){
  addTerm(a, b, N, G, H, edges);
  addTerm(n(a, N), n(b, N), N, G, H, edges);
}

void addBothORNone(int a, int b, int N, vector<vector<int> > & G, vector<vector<int> > & H, set<pi> & edges){
  addTerm(n(a,N), b, N, G, H, edges);
  addTerm(a, n(b, N), N, G, H, edges);
}

void dfs1(int x, vector<bool> & visited, vector<vector<int> > & G, vector<int> & order){
  if (visited[x]) return;
  visited[x] = true;

  for (int y : G[x]){
    dfs1(y, visited, G, order);
  }
  order.push_back(x);
}

void dfs2(int x, int K, vector<vector<int> > & H, vector<int> & SCC){
  if (SCC[x] != -1) return;
  SCC[x] = K;

  for (int y : H[x]){
    dfs2(y, K, H, SCC);
  }
}

void solve(){
  int N; cin >> N;

  bool impossible=false;
  vector<pi> pos(N+1, pi(INF,INF));
  for (int i=0; i<N; ++i){
    int x; cin >> x;

    if (pos[x].second != INF){
      impossible = true;
      continue;
    } else if (pos[x].first == INF){
      pos[x].first = i;
    } else {
      pos[x].second = i;
    }
  }
  for (int i=0; i<N; ++i){
    int x; cin >> x;

    if (pos[x].second != INF){
      impossible = true;
      continue;
    } else if (pos[x].first == INF){
      pos[x].first = -i-1;
    } else {
      pos[x].second = -i-1;
    }
  }

  if (impossible){
    cout << "-1\n";
    return;
  }

  vector<vector<int> > G(2*N), H(2*N);
  set<pi> edges;
  for (int i=1; i<=N; ++i){
    int a = pos[i].first, b = pos[i].second;
    if (b == INF) {
      cout << "-1\n";
      return;
    }

    bool up1 = a >= 0, up2 = b >= 0;
    int pos1 = (up1 ? a : -a-1), pos2 = (up2 ? b : -b-1);

    if (pos1 == pos2){
      continue;
    }

    if (up1 == up2){
      addXOR(pos1, pos2, N, G, H, edges);
    } else {
      addBothORNone(pos1, pos2, N, G, H, edges);
    }
  }

  vector<bool> visited(2*N, false);
  vector<int> order;
  for (int i=0; i<2*N; ++i){
    dfs1(i, visited, G, order);
  }

  vector<int> SCC(2*N, -1);
  int K=0;
  for (int i = 2*N-1; i>=0; --i){
    int node = order[i];
    if (SCC[node] == -1){
      dfs2(node, K, H, SCC);
      ++K;
    }
  }

  vector<vector<int> > DAG(K);
  vector<int> inEdges(K, 0);
  for (pi edge : edges){
    int u = edge.first, v = edge.second;
    int a = SCC[u], b = SCC[v];

    if (a != b){
      DAG[a].push_back(b);
      inEdges[b]++;
    }
  }

  vector<int> SCCVal(K, 0);
  for (int i=0; i<2*N; ++i){
    int a = SCC[i];
    SCCVal[a] += (i < N ? +1 : -1);
  }

  priority_queue<pi> cola;
  for (int i=0; i<K; ++i){
    if (inEdges[i] == 0) cola.push(pi(SCCVal[i], i));
  }

  vector<int> topoSort(K);
  int ix=0;
  while(!cola.empty()){
    int u = cola.top().second; cola.pop();

    topoSort[u] = ix; ++ix;

    for (int v : DAG[u]){
      --inEdges[v];

      if (inEdges[v] == 0){
        cola.push(pi(SCCVal[v], v));
      }
    }
  }

  vector<bool> res(N);
  for (int i=0; i<N; ++i){
    int a = SCC[i], b = SCC[n(i, N)];

    if (a==b){
      cout << "-1\n";
      return;
    }

    res[i] = topoSort[a] > topoSort[b];
  }

  vector<int> ans;
  for (int i=0; i<N; ++i){
    if (res[i]) ans.push_back(i+1);
  }

  cout << ans.size() << '\n';
  for (int x : ans) cout << x << ' ';
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}