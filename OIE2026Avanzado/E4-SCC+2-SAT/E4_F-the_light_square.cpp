#include <iostream>
#include <vector>
#include <queue>
#include <set>

using namespace std;

#define pi pair<int,int> // redoing vainas

int n(int x, int N){
  return (x >= 2*N ? x-2*N : 2*N+x);
}

int r(int i, int N){
  return i;
}

int c(int i, int N){
  return i+N;
}

void addEdge(int a, int b, int N, vector<vector<int> > & G, vector<vector<int> > & H, vector<pi> & edges, set<pi> & terms){
  if (a > b) swap(a,b);
  if (terms.count(pi(a,b))) return;
  terms.insert(pi(a,b));

  int u1 = n(a, N), v1 = b;
  int u2 = n(b, N), v2 = a;

  edges.push_back(pi(u1, v1));
  edges.push_back(pi(u2, v2));

  G[u1].push_back(v1);
  G[u2].push_back(v2);

  H[v1].push_back(u1);
  H[v2].push_back(u2);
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
  int N; cin >> N;
  int N2 = 4*N;

  vector<string> start(N), end(N);
  for (string & str : start) cin >> str;
  for (string & str : end) cin >> str;
  string wand; cin >> wand;

  vector<pi> edges;
  set<pi> terms;
  vector<vector<int> > G(N2), H(N2); // row -> [0, N), col -> [N, 2*N)
  for (int i=0; i<N; ++i){
    for (int j=0; j<N; ++j){
      int ac = start[i][j], bc = end[i][j], wb1 = wand[j], wb2 = wand[i]; 
      int w1 = r(i, N), w2 = c(j, N); // w1 row, w2 col

      if (ac != bc){
        if (wb1 == '0' && wb2 == '0'){
          cout << "-1\n";
          return;
        } else if (wb1 == '1' && wb2 == '1'){
          addEdge(w1, w2, N, G, H, edges, terms);
          addEdge(n(w1, N), n(w2, N), N, G, H, edges, terms);
        } else if (wb1 == '1'){
          addEdge(w1, w1, N, G, H, edges, terms);
        } else if (wb2 == '1'){
          addEdge(w2, w2, N, G, H, edges, terms);
        }
      } else if (!(wb1 == '0' && wb2 == '0')) {
        if (wb1 == '1' && wb2 == '1'){
          addEdge(n(w1, N), w2, N, G, H, edges, terms);
          addEdge(w1, n(w2, N), N, G, H, edges, terms);
        } else if (wb1 == '1'){
          addEdge(n(w1, N), n(w1, N), N, G, H, edges, terms);
        } else if (wb2 == '1'){
          addEdge(n(w2, N), n(w2, N), N, G, H, edges, terms);
        }
      }
    }
  }

  vector<bool> visited(N2, false);
  vector<int> order;
  for (int i=0; i<N2; ++i){
    dfs1(i, G, visited, order);
  }

  vector<int> SCC(N2, -1);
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

  vector<bool> res(2*N);
  for (int i=0; i<2*N; ++i){
    int a = i, b = n(i, N);
    int c1 = SCC[a], c2 = SCC[b]; // component 1,2

    if (c1 == c2){
      cout << "-1\n";
      return;
    }

    res[i] = (topoSort[c1] > topoSort[c2]);
  }

  vector<int> rows, cols;
  for (int i=0; i<N; ++i){
    if (res[i]) rows.push_back(i);
  }
  for (int i=N; i<2*N; ++i){
    if (res[i]) cols.push_back(i-N);
  }

  cout << rows.size() + cols.size() << '\n';
  for (int rw : rows){
    cout << "row " << rw << '\n';
  }
  for (int cl : cols){
    cout << "col " << cl << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}