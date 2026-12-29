#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<int> > Grafo;
vector<bool> visited;
vector<bool> tieneGuardiaUV;
bool isBipartito = true;

void sum(pair<int,int> & one, pair<int,int> & two){
  one.first += two.first;
  one.second += two.second;
}

pair<int,int> dfs(int vertice, bool conGuardia){
  if (!isBipartito) return pair<int,int>(0,0);

  if (visited[vertice]){
    if (tieneGuardiaUV[vertice] != conGuardia){
      isBipartito=false;
    }
    return pair<int,int>(0,0);
  }

  tieneGuardiaUV[vertice] = conGuardia;
  visited[vertice] = true;

  pair<int,int> guardiaComponente(conGuardia, !conGuardia);

  for (int i = 0; i < Grafo[vertice].size();i++){
    pair<int,int> cantidadGuardiasLC = dfs(Grafo[vertice][i], !conGuardia);
    sum(guardiaComponente, cantidadGuardiasLC);
  }

  return guardiaComponente;
}

bool solve(){
  int V, A;
  cin >> V >> A;
  isBipartito = true;
  if (!cin) return false;

  Grafo.assign(V+1, vector<int>());
  visited.assign(V+1, false);
  tieneGuardiaUV.assign(V+1, false);

  while (A--)
  {
    int u, v;
    cin >> u >> v;
    Grafo[u].push_back(v);
    Grafo[v].push_back(u);
  }

  int guardias = 0;

  for (int i = 0; i<V; i++){
    if (!visited[i]){
      pair<int,int> guardiasActuales = dfs(i, false);
      guardias += min(guardiasActuales.first, guardiasActuales.second); // se pueden alternar los guaridas (vacio/guardia) para minimizar costes
    }
  }

  if (!isBipartito){
    cout << "IMPOSIBLE\n";
  } else {
    cout << guardias << '\n';
  }

  return true;
}

int main(){
  while (solve());
  return 0;
}
