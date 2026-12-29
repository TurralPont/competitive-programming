#include <iostream>
#include <vector>

using namespace std;

bool DFS_Tree(int i, int p, vector<bool> & visited, vector<vector<int> > & Grafo){
  if (visited[i]) return false;
  visited[i] = true;

  bool res = true;
  for (int v : Grafo[i]){
    if (v == p) continue;
    
    res &= DFS_Tree(v, i, visited, Grafo);
  }

  return res;
}

bool solve(){
  int V, A; cin >> V >> A;
  if (!cin) return false;

  int single=0, tree=0, ciclo=0;
  vector<vector<int> > Grafo(V+1);
  vector<bool> visited(V+1, false);

  for (int i=0; i<A; ++i){
    int u, v; cin >> u >> v;
    Grafo[u].push_back(v);
    Grafo[v].push_back(u);
  }

  for (int i=1; i<=V; ++i){
    if (visited[i]) continue;

    if (Grafo[i].empty()){
      single++;
      continue;
    } 

    if (DFS_Tree(i, -1, visited, Grafo)){
      tree++;
    } else {
      ciclo++;
    }
  }

  cout << single << ' ' << tree << ' ' << ciclo << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}