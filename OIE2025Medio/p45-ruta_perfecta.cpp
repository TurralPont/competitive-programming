#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <map>

using namespace std;

#define pi pair<int, int>
#define pii pair<int, pi>

const int INF = 1e9;

struct Camino {
  int destino, coste, tipo;
  Camino(int d, int c, int t): destino(d), coste(c), tipo(t) {};
};

map<string, int> tipos;
string nombres[3] = {"grava", "vegetacion", "empedrado"};

void previo( vector<vector<pi> > & previos, int v, int t){
  pi prev = previos[v][t];
  if (prev.first == -1) {
    cout << v;
    return;
  }

  previo(previos, prev.first, prev.second);
  cout << ' ' << nombres[t] << ' ' << v;
}

bool solve(){
  int V, A; cin >> V >> A; // vertices aristas
  if (!cin) return false;

  vector<vector<Camino> > Ruta(V+1);
  for (int i=0; i<A; ++i){
    int u, v, c; string tipo;
    cin >> u >> v >> c >> tipo;
    Ruta[u].push_back(Camino(v, c, tipos[tipo]));
    Ruta[v].push_back(Camino(u, c, tipos[tipo]));
  }

  int Q; cin >> Q; // queries
  while(Q--){
    int O, D; cin >> O >> D;

    vector<vector<int> > dist(V+1, vector<int>(3, 1e9));
    dist[O][0] = 0; dist[O][1] = 0; dist[O][2] = 0;
    // [vertice][camino previo] -> tiempo

    vector<vector<pi> > prev(V+1, vector<pi>(3, pi(-1, 0)));
    // [vertice][camino previo] -> {v prev, t prev}

    priority_queue<pii, vector<pii>, greater<pii> > pq;
    pq.push(pii(0, pi(O, 0))); pq.push(pii(0, pi(O, 1))); pq.push(pii(0, pi(O, 2)));
    // coste - (vertice - tipo)

    int minDistance = INF;
    int destinoType;

    while(!pq.empty()){
      pii tp = pq.top(); pq.pop();
      int coste = tp.first; 
      int v = tp.second.first, p = tp.second.second;

      if (coste > dist[v][p]) continue;

      if (v == D) {
        minDistance = coste;
        destinoType = p;
        break;
      }

      for (Camino path : Ruta[v]){
        int u = path.destino, w = path.coste, t = path.tipo;

        if (dist[u][t] > coste + w && p!=t){
          dist[u][t] = coste + w;
          prev[u][t] = pi(v, p);
          pq.push(pii(coste+w, pi(u, t)));
        }
      }
    }

    if (minDistance == INF) cout << "NO HAY RUTA\n";
    else {
      cout << minDistance << '\n';
      previo(prev, D, destinoType);
      cout << '\n';
    }
  }

  cout << "---\n";
  return true;
}

int main(){
  ios::sync_with_stdio(0); 
  cin.tie(NULL);

  tipos["grava"] = 0;
  tipos["vegetacion"] = 1;
  tipos["empedrado"] = 2;

  while(solve());
  return 0;
}