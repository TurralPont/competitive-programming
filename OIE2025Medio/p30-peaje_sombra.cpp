#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

vector<int> BFS(int origin, vector<vector<int> > & Grafo){
  vector<int> distancia(Grafo.size(), -1); distancia[origin] = 0;
  queue<int> adyacentes; adyacentes.push(origin);

  while(!adyacentes.empty()){
    int vertice = adyacentes.front(); adyacentes.pop();

    for (int w : Grafo[vertice]){
      if (distancia[w] == -1){
        distancia[w] = distancia[vertice]+1;
        adyacentes.push(w);
      }
    }
  }

  return distancia;
}

bool solve(){
  int V, A, alex, lucas, trabajo;
  cin >> V >> A >> alex >> lucas >> trabajo;
  if (!cin) return false;

  vector<vector<int> > Ciudad(V+1);

  for (int i=0; i<A; ++i){
    int u, v; cin >> u >> v;
    Ciudad[u].push_back(v);
    Ciudad[v].push_back(u);
  }

  vector<int> distanciaAlex = BFS(alex, Ciudad);
  vector<int> distanciaLucas = BFS(lucas, Ciudad);
  vector<int> distanciaTrabajo = BFS(trabajo, Ciudad);

  int minDistance=INF;

  for (int i=1; i<=V; ++i){
    minDistance = min(minDistance, distanciaAlex[i]+distanciaLucas[i]+distanciaTrabajo[i]);
  }

  cout << minDistance << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}