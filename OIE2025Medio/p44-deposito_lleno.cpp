#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int, int>
#define pii pair<int, pi>

const int INF = 1e9;

bool solve() {
  int N, M; cin >> N >> M;
  if (!cin) return false;

  vector<int> precios(N+1);
  for (int i=1; i<=N; ++i){
    cin >> precios[i];
  }
  
  vector<vector<pi> > carreteras(N+1);

  for (int i = 0; i<M; ++i) {
    int a, b, c;
    cin >> a >> b >> c;
    carreteras[a].push_back(pi(c,b));
    carreteras[b].push_back(pi(c,a));
  }

  int Q; cin >> Q;
  while (Q--)
  {
    int espacio, origen, destino;
    cin >> espacio >> origen >> destino;

    vector<vector<int> > dist(N+1, vector<int>(espacio+1, INF));
    dist[origen][0] = 0;

    priority_queue<pii, vector<pii>, greater<pii> > pq;
    pq.push(pii(0, pi(0, origen)));

    int minCost = INF;

    while (!pq.empty())
    {
      int coste = pq.top().first;
      int v = pq.top().second.second;
      int comb = pq.top().second.first;
      pq.pop();

      int precio = precios[v];

      if (dist[v][comb] < coste) continue;

      if (v == destino && minCost > coste){
        minCost = coste;
        break;
      } 

      if (comb < espacio && dist[v][comb+1] > coste+precio){
        dist[v][comb+1] = coste+precio;
        pq.push(pii(coste+precio, pi(comb+1, v)));
      }

      for (pi par : carreteras[v]){
        int w = par.second, c = par.first;

        if (comb >= c && dist[w][comb-c] > coste){
          dist[w][comb-c] = coste;
          pq.push(pii(coste, pi(comb-c, w)));
        }
      }
    }

    if (minCost == INF) cout << "IMPOSIBLE\n";
    else cout << minCost << '\n';
  }
  
  cout << "---\n";
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}