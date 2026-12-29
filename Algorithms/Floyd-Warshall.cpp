#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

void Floyd(vector<vector<int> > & Grafo, vector<vector<int> > & prev){

  for (int i=0; i<prev.size(); ++i){
    for (int j=0; j<prev.size(); ++j){
      if (i!=j && Grafo[i][j] != INF){
        prev[i][j] = i;
      }
    }
  }

  for (int k=0; k<Grafo.size(); ++k){
    for (int i=0; i<Grafo.size(); ++i){
      for (int j=0; j<Grafo.size(); ++j){
        int dt = Grafo[i][k] + Grafo[k][j];

        if (i==j && dt < 0){
          cout << "CICLOS NEGATIVOS: todos desde " << i << " tienen distancia -infinito\n";
        }

        if (dt < Grafo[i][j]){
          Grafo[i][j] = dt;
          prev[i][j] = prev[k][j];
        }
      }
    }
  }
}

void irDe(vector<vector<int> > & Grafo, vector<vector<int> > & prev, int u, int v){
  if (u == v){
    cout << u;
  } else if (Grafo[u][v]==INF){
    return;
  } else {
    irDe(Grafo, prev, u, prev[u][v]);
    cout << " -> " << v;
  }
}

int main(){
  int V, A;
  cin >> V >> A;
  vector<vector<int> > Grafo(V+1, vector<int>(V+1, INF));
  vector<vector<int> > prev(V+1, vector<int>(V+1, -1));

  for (int i=0; i<A; ++i){
    int u, v, c; cin >> u >> v >> c;
    Grafo[u][v] = c;
  }

  Floyd(Grafo, prev);

  int T; cin >> T;
  for (int i=0; i<T; ++i){
    int u, v; cin >> u >> v;
    cout << Grafo[u][v] << '\n';
    irDe(Grafo, prev, u, v);
    cout << '\n';
  }

  return 0;
}