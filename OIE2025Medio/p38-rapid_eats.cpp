#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

int dijkstra(vector<vector<pair<int,int> > > & grafo, int O, int D){
  priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
  vector<int> dist(grafo.size(), INF);
  pq.push(pair<int,int>(0, O));
  dist[O] = 0;

  while(!pq.empty()){
    pair<int,int> tp = pq.top(); pq.pop();
    int c = tp.first, v = tp.second;

    if (dist[v] < c) continue;

    for (pair<int,int> par : grafo[v]){
      int w = par.second, cost = par.first;

      if (c + cost < dist[w]){
        dist[w] = c + cost;
        pq.push(pair<int,int>(c+cost, w));
      }
    }
  }

  return dist[D];
}

bool solve(){
  int V, A; cin >> V >> A;
  if (!cin) return false;

  vector<vector<pair<int,int> > > Ciudad(V+1);
  for (int i=0; i<A; ++i){
    int u, v, c; cin >> u >> v >> c;

    Ciudad[u].push_back(pair<int,int>(c,v));
    Ciudad[v].push_back(pair<int,int>(c,u));
  }

  int K; cin >> K;
  for (int i=0; i<K; ++i){
    int a, b; cin >> a >> b;
    int d = dijkstra(Ciudad, a, b);
    if (d == INF) cout << "NO LLEGA\n";
    else cout << d << '\n';
  }

  cout << "---\n";
  return true;
}

int main(){
  while(solve());
  return 0;
}