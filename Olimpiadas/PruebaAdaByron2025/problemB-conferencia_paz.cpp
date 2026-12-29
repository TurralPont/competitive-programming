#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define vi vector<int>
#define vvi vector<vi>
#define pi pair<int,int>
#define vpi vector<pi>
#define vvpi vector<vpi>

const int INF = 1e9;

vi dijkstra(vvpi & Grafo, vi inicios){
  vi dist(Grafo.size(), INF);
  priority_queue<pi, vpi, greater<pi> > pq;

  for (int x : inicios){
    dist[x] = 0;
    pq.push(pi(0, x));
  }

  while(!pq.empty()){
    int coste = pq.top().first;
    int v = pq.top().second;
    pq.pop();

    if (dist[v] < coste) continue;

    for (pi par : Grafo[v]){
      int u = par.first;
      int w = par.second;

      if (dist[u] > coste + w){
        dist[u] = coste + w;
        pq.push(pi(coste+w, u));
      }
    }
  }

  return dist;
}

bool solve(){
  int N, M; cin >> N >> M;
  if (!cin) return false;

  vvpi Ciudad(N+1);

  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;
    Ciudad[u].push_back(pi(v, w));
    Ciudad[v].push_back(pi(u, w));
  }

  int R; cin >> R;
  vi aldeasR(R);
  for (int & x : aldeasR) cin >> x;

  int B; cin >> B;
  vi aldeasB(B);
  for (int & x : aldeasB) cin >> x;

  vi distR = dijkstra(Ciudad, aldeasR);
  vi distB = dijkstra(Ciudad, aldeasB);

  int minimo = INF, aldea; 
  for (int i=1; i <= N; ++i){
    if (distR[i] > 0 && distB[i] > 0){
      if (minimo > abs(distB[i] - distR[i])){
        aldea = i;
        minimo = abs(distB[i] - distR[i]);
      }
    }
  }
  
  cout << aldea << ' ' << minimo << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}

/*
&& distR[i] < INF && distB[i] < INF
*/