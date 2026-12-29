#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>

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

int dfs3(int x, vector<vector<int> > & DAG, vector<bool> & visited){
  if (visited[x]) return -1;
  visited[x] = true;

  if (DAG[x].empty()){
    return x;
  }

  int res=-1;
  for (int y : DAG[x]){
    res = dfs3(y, DAG, visited);

    if (res!=-1) return res;
  }

  return res;
}

void solve(){
  int N, M; cin >> N >> M;

  vector<pi> edges(M);
  vector<vector<int> > G(N+1), H(N+1); // H = G^R
  for (int i=0; i<M; ++i){
    int a, b; cin >> a >> b;

    edges[i] = pi(a,b);
    G[a].push_back(b);
    H[b].push_back(a);
  }

  // Kosaraju's

  vector<bool> visited(N+1, false);
  vector<int> order;
  for (int i=1; i<=N; ++i){
    dfs1(i, G, visited, order);
  }

  vector<int> SCC(N+1, -1), leaderSCC; // We choose an arbitrary representative node for each SCC
  int K=0;
  for (int i=N-1; i>=0; --i){
    int x = order[i];
    if (SCC[x] != -1) continue;

    leaderSCC.push_back(x);
    dfs2(x, K, H, SCC);
    ++K;
  }

  if (K==1){
    cout << "0\n";
    return;
  }

  // Build condensed graph

  vector<vector<int> > DAG(K);
  vector<int> inEdge(K,0);
  for (pi par : edges){
    int u = SCC[par.first], v = SCC[par.second];

    if (u != v){
      DAG[u].push_back(v);
      inEdge[v]++;
    }
  }

  queue<int> sources;
  for (int i=0; i<K; ++i){
    if (inEdge[i] == 0){
      sources.push(i);
    }
  }

  vector<int> s1, t1, s2, t2; // s1-t1 pairs source-sink; s2,t2 -> non paired sources,sinks
  visited.assign(K, false);
  while (!sources.empty()){
    int v = sources.front(); sources.pop();
    int w = dfs3(v, DAG, visited);

    if (w != -1){
      s1.push_back(v);
      t1.push_back(w);
    } else {
      s2.push_back(v);
    }
  }
  for (int i=0; i<K; ++i){
    if (!visited[i] && DAG[i].empty()){
      t2.push_back(i);
    }
  }

  int p = s1.size();
  vector<pi> res;
  for (int i=0; i+1<p; ++i){ // build "main cycle"
    res.push_back(pi(t1[i], s1[i+1]));
  }
  res.push_back(pi(t1.back(), s1.front()));

  int A=s2.size(), B=t2.size();
  for (int i=0; i<max(A, B); ++i){ // build "outside cycles"
    int v = (i < A ? s2[i] : s1.front());
    int w = (i < B ? t2[i] : s1.front());

    res.push_back(pi(w,v));
  }

  cout << res.size() << '\n'; 
  for (pi par : res){
    int a = leaderSCC[par.first], b = leaderSCC[par.second];
    cout << a << ' ' << b << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}