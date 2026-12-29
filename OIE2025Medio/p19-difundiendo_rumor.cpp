#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

vector<vector<int> > Grafo;
vector<bool> visited;
vector<int> gold;

int DFS_minGold(int i){
  if (visited[i]) return 0;
  visited[i] = true;

  int minGold = gold[i];
  for (int v : Grafo[i]){
    int actualGold = DFS_minGold(v);
    if (actualGold) minGold = min(minGold, actualGold);
  }

  return minGold;
}

bool solve(){
  int V, A; cin >> V >> A; // vertices(personas) - aristas(amistades)
  if (!cin) return false;

  Grafo.assign(V+1, vector<int>());
  visited.assign(V+1, false);
  gold.assign(V+1, 0);

  for (int i=1; i <= V; ++i){
    cin >> gold[i];
  }

  for (int i=0; i<A; ++i){
    int u, v; cin >> u >> v;
    Grafo[u].push_back(v);
    Grafo[v].push_back(u);
  } 

  int totalGold = 0;
  for (int i=1; i<=V; ++i){
    totalGold += DFS_minGold(i);
  } 

  cout << totalGold << '\n';
  return true;
}

int main(){
  while(solve());
  return 0;
}