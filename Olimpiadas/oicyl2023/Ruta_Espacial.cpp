#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <queue>

using namespace std;

#define pi pair<int, int>
#define pii pair<int, pi>

const int INF = 1e9;

bool revisarCiclo(vector<int> &prev, int og, int i, int O){
  while (prev[i] != -1){
    if (i == og) return false;
    i = prev[i];
  }
  
  return true;
}

void printPath(vector<int> &prev, vector<string> &nombres, int i) {
  if (prev[i] == -1) {
    cout << nombres[i];
    return;
  }

  printPath(prev, nombres, prev[i]);
  cout << ' ' << nombres[i];
}

void solve() {
  string origen, destino;
  cin >> origen >> destino;
  
  unordered_map<string, int> id;
  vector<string> nombres;
  vector<pii> Aristas;

  string v; cin >> v;
  int ix = 0;
  bool reading = true;

  while (reading) {
    int ID;
    if (!id.count(v)) {
      nombres.push_back(v);
      ID = ix;
      id[v] = ix++;
    } else {
      ID = id[v];
    }

    while (true) {
      string u; cin >> u;
      if (!cin) {
        reading = false;
        break;
      }

      int w; cin >> w;
      if (!cin) {
        cin.clear();
        v = u;
        break;
      }

      int ID2;
      if (!id.count(u)) {
        nombres.push_back(u);
        ID2 = ix;
        id[u] = ix++;
      } else {
        ID2 = id[u];
      }

      Aristas.push_back(pii(w, pi(ID, ID2)));
    }
  }

  int O = id.count(origen) ? id[origen] : -1;
  int D = id.count(destino) ? id[destino] : -1;

  if (O == -1 || D == -1) {
    cout << "NO_HAY_RUTA\n";
    return;
  }

  int N = nombres.size();
  vector<int> dist(N, INF);
  vector<int> prev(N, -1);
  dist[O] = 0;

  for (int i = 0; i < N - 1; ++i) {
    for (pii arista : Aristas) {
      int v = arista.second.first, u = arista.second.second;
      int w = arista.first;

      if (dist[v] < INF && dist[u] > dist[v] + w && revisarCiclo(prev, u, v, O)) { 
        prev[u] = v;
        dist[u] = dist[v] + w;
      }
    }
  }

  if (dist[D] == INF) {
    cout << "NO_HAY_RUTA\n";
    return;
  }

  printPath(prev, nombres, D);
  cout << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}