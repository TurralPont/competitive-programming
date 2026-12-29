#include <set>
#include <queue>
#include <string>
#include <cstring>
#include <iostream>
#include <vector>
#include <map>

using namespace std;

const int INF = 1e9;

void solve(){
  int N; cin >> N;
  map<string, vector<int> > compradores;

  for (int i=0; i<N; ++i){
    string product; cin >> product;
    if (!compradores.count(product)){
      compradores[product].push_back(0);
    }
  }

  int C; cin >> C;
  vector<vector<int> > Grafo(C+1);

  for (int i=1; i<=C; ++i){
    int K; cin >> K;

    for (int j=0; j<K; ++j){
      string prod; cin >> prod;

      for (int client : compradores[prod]){
        Grafo[i].push_back(client);
        Grafo[client].push_back(i);
      }

      compradores[prod].push_back(i);
    }
  }

  vector<int> dist(C+1, -1);
  dist[0] = 0;
  
  queue<int> adyacentes; adyacentes.push(0);
  while(!adyacentes.empty()){
    int v = adyacentes.front(); adyacentes.pop();

    for (int u : Grafo[v]){
      if (dist[u] == -1){
        dist[u] = dist[v]+1; 
        adyacentes.push(u);
      }
    }
  }

  for (int i=1; i<=C; ++i){
    cout << dist[i] << '\n';
  }
}

int main(){
  solve();
  return 0;
}