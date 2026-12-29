#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int DFS_entry(int i, int p, vector<vector<int> > & Graph, int N, vector<int> & visited){
  if (visited[i] == -1) return i;
  if (visited[i] == 1) return -1;
  visited[i] = -1;

  int res = -1;
  for (int v : Graph[i]){
    if (v == p) continue;

    res = max(res, DFS_entry(v, i, Graph, N, visited)); 
  }

  visited[i] = 1;
  return res;
}

int BFS(int O, int D,  vector<vector<int> > & Graph, int N){
  vector<int> dist(N+1, -1);
  dist[O] = 0;

  queue<int> ady; 
  ady.push(O);

  while(!ady.empty()){
    int v = ady.front(); ady.pop();
    
    if (v == D) return dist[v];

    for (int u : Graph[v]){
      if (dist[u] == -1){
        dist[u] = dist[v] + 1;
        ady.push(u);
      }
    }
  }

  return dist[D];
}

void solve(){
  int N, A, B; cin >> N >> A >> B;

  vector<vector<int> > Graph(N+1);
  for (int i=0; i<N; ++i){
    int u, v; cin >> u >> v;
    Graph[u].push_back(v);
    Graph[v].push_back(u);
  }

  if (A==B){
    cout << "NO\n";
    return;
  }

  vector<int> visited(N+1, 0);
  int D = DFS_entry(B, -1, Graph, N, visited);

  int aD = BFS(A, D, Graph, N);
  int bD = BFS(B, D, Graph, N);

  cout << (bD < aD ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}