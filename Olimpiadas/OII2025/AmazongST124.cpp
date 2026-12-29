#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>

vector<vector<pi> > Grafo;
vector<int> dist;

int DFS_third(int i, int p, const int uno, const int dos){
  int sum = 0;

  int d = dist[i] - dist[dos]; 
  if (d == dist[dos] - dist[uno]) {
    sum++;
  } 
  
  for (pi par : Grafo[i]){
    int v = par.first, w = par.second;
    if (v == p) continue;

    sum += DFS_third(v, i, uno, dos);
  }

  return sum;
}

int DFS_second(int i, int p, const int o){
  int sum = 0;

  for (pi par : Grafo[i]){
    int v = par.first, w = par.second;
    if (v == p) continue;

    sum += DFS_second(v, i, o) + DFS_third(v, i, o, i);;
  }

  return sum;
}

int DFS_first(int i, int p){
  int sum = 0;
  for (pi par : Grafo[i]){
    int v = par.first, w = par.second;
    if (v == p) continue;
    
    sum += DFS_second(v, i, i);
  }

  return sum;
}

void solve(){
  int N; cin >> N; 

  Grafo = vector<vector<pi> >(N+1);
  
  for (int i=0; i<N-1; ++i){
    int u, v, w; cin >> u >> v >> w;
    Grafo[u].push_back(pi(v,w));
    Grafo[v].push_back(pi(u,w));
  }

  dist = vector<int>(N+1); dist[1] = 0;
  vector<int> padre(N+1); padre[1] = 1;
  queue<int> adyacentes; adyacentes.push(1); // no hay bucles, no dijkstra. 
  while(!adyacentes.empty()){
    int u = adyacentes.front();
    adyacentes.pop();

    for (pi par : Grafo[u]){
      int v = par.first, w = par.second;

      if (v == padre[u]) continue;  // vuelve atras
      dist[v] = dist[u] + w;
      adyacentes.push(v);
      padre[v] = u;
    }
  }
  int res = 0;
  for (int i=1; i<=N; ++i) {
    res += DFS_first(i,padre[i]);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}