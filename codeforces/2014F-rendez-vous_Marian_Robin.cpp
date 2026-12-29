#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>

struct Pos {
  int n, h, d;

  Pos (int _n, int _h, int _d) : n(_n), h(_h), d(_d) {}
};

bool operator<(Pos a, Pos b){
  return (a.d > b.d || (a.d == b.d && b.h == 1));
}

const int INF = 1e18;

vector<vector<int> > dijkstra(int O, vector<vector<pi> > & Graph, vector<bool> & horse, int N){
  vector<vector<int> > dist(N+1, vector<int>(2, INF));
  dist[O][0] = 0;
  
  priority_queue<Pos> pq;
  pq.push(Pos(O, 0, 0));
  while(!pq.empty()){
    Pos act = pq.top(); pq.pop();
    int v = act.n, h = act.h, d = act.d; 

    if (d > dist[v][h]) continue;

    for (pi par : Graph[v]){
      int u = par.first, w = par.second;
      if (h == 1) w = w/2;

      int nd = d + w;
      if (nd < dist[u][h]){
        dist[u][h] = nd;
        pq.push(Pos(u, h, nd));
      }
    }

    if (h == 0 && horse[v] && dist[v][1] > d){
      dist[v][1] = d;
      pq.push(Pos(v, 1, d));
    }
  }

  return dist;
}

void solve(){
  int N, M, H; cin >> N >> M >> H;

  vector<bool> horse(N+1, false);
  for (int i=0; i<H; ++i){
    int x; cin >> x;
    horse[x] = true;
  }

  vector<vector<pi> > Graph(N+1);
  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;
    Graph[u].push_back(pi(v,w));
    Graph[v].push_back(pi(u,w));
  }

  vector<vector<int> > distA = dijkstra(1, Graph, horse, N), distB = dijkstra(N, Graph, horse, N);
  int mnD=INF;
  for (int i=1; i<=N; ++i){
    mnD = min(mnD, max(min(distA[i][0], distA[i][1]), min(distB[i][0], distB[i][1]))); // maximo (el otro espera) de entre caballo y no
  }

  cout << (mnD >= INF ? -1 : mnD) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}