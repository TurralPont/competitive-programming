#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N; cin >> N; // arbol lineal SubTask (mal)

  vector<vector<pi> > Grafo(N);
  for (int i=0; i<N-1; ++i){
    int u, v, w; cin >> u >> v >> w;
    Grafo[u].push_back(pi(v,w));
    Grafo[v].push_back(pi(u,w));
  }

  vector<int> dist(N+1, -1); dist[1] = 0;
  queue<int> adyacentes; adyacentes.push(1); // no hay bucles, no dijkstra. 
  while(!adyacentes.empty()){
    int u = adyacentes.front();

    for (pi par : Grafo[u]){
      int v = par.first, w = par.second;

      if (dist[v] != -1) continue;  
      dist[v] = dist[u] + w;
    }
  }

  int res = 0;
  
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}