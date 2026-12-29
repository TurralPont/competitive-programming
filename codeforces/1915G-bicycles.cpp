#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>

const int MAX_S = 1000;
const int INF = 3e18;

struct Pos {
  int n, s, d;

  Pos (int _n, int _s, int _d) : n(_n), s(_s), d(_d) {}
};

bool operator<(Pos a, Pos b){
  return (a.d > b.d || (a.d == b.d && b.s <= a.s));
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<pi> > Graph(N+1);
  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;
    Graph[u].push_back(pi(v,w));
    Graph[v].push_back(pi(u,w));
  }

  vector<int> bicycle(N+1, false);
  for (int i=1; i<=N; ++i){
    cin >> bicycle[i];
  }

  vector<vector<int> > dist(N+1, vector<int>(MAX_S+1, INF));
  dist[1][bicycle[1]] = 0;

  priority_queue<Pos> pq;
  pq.push(Pos(1, bicycle[1], 0));

  int res=-1;
  while(!pq.empty()){
    Pos act = pq.top(); pq.pop();
    int v = act.n, s = act.s, d = act.d;

    if (dist[v][s] < d) continue;

    if (v == N) {
      res = d;
      break;
    }

    for (pi par : Graph[v]){
      int u = par.first, w = par.second * s;

      int nd = d + w;
      if (nd < dist[u][s]){
        dist[u][s] = nd;
        pq.push(Pos(u, s, nd));
      }
    }

    int ns = bicycle[v];
    if (ns < s && dist[v][ns] > d){
      dist[v][s] = d;
      pq.push(Pos(v, ns, d));
    }
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}