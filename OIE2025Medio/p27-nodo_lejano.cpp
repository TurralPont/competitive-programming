#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int BFS_maxNodes(int origin, int limit, vector<vector<int> > & Grafo){
  if (limit == 0) return 1;

  int total=0;
  vector<int> time(Grafo.size(), -1); time[origin] = limit;
  queue<int> adyacentes; adyacentes.push(origin);

  while(!adyacentes.empty()){
    int w = adyacentes.front(); adyacentes.pop(); 
    total++;

    if (time[w] == 0) continue; 

    for (int v : Grafo[w]){
      if (time[v] != -1) continue;
      time[v] = time[w]-1;
      adyacentes.push(v);
    }
  }

  return total;
}

bool solve(){
  int V, A; cin >> V >> A; // vertices - aristas
  if (!cin) return false;
  
  vector<vector<int> > Grafo(V+1);

  for (int i=0; i<A; ++i){
    int u, v; cin >> u >> v;
    Grafo[u].push_back(v);
    Grafo[v].push_back(u);
  }

  int N; cin >> N; // consultas
  for (int i=0; i<N;++i){
    int origin, limit; cin >> origin >> limit;
    cout << V - BFS_maxNodes(origin, limit, Grafo) << '\n';
  }
  
  cout << "---\n";
  return true;
}

int main(){
  while(solve());
  return 0;
}