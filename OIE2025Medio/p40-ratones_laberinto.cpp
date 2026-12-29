#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pii pair<int,int>

const int INF = 1e9;

bool solve(){
  int V, O, T, A; cin >> V >> O >> T >> A;
  if (!cin) return false;

  vector<vector<pii> > Laberinto(V+1);
  for (int i=0; i<A; ++i){
    int a, b, c; cin >> a >> b >> c;
    Laberinto[b].push_back(pii(c,a));

    // Revertimos el grafo
  }

  vector<int> dist(V+1, INF);
  priority_queue<pii, vector<pii>, greater<pii> > pq;
  pq.push(pii(0, O));
  dist[O] = 0;

  while(!pq.empty()){
    pii top = pq.top(); pq.pop();
    int coste = top.first, v = top.second;

    if (dist[v] < coste) continue;

    for (pii par : Laberinto[v]){
      int c = par.first, w = par.second;

      if (coste + c < dist[w] && coste+c <= T){
        dist[w] = coste+c;
        pq.push(pii(coste+c, w));
      }
    }
  } 
  
  int total = 0;
  for (int v : dist){
    if (v <= T) ++total;
  }

  cout << total - 1 << '\n'; // quitamos la salida
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}