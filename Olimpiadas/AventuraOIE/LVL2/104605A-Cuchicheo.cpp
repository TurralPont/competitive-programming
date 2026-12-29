#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void buildPath(int i, vector<int> & prev){
  if (prev[i] == -1) return;
  else if (prev[i] == 0){
    cout << i;
    return;
  }

  buildPath(prev[i], prev);
  cout << ' ' << i;
}

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > Grafo(N);
  for (int i=0; i<M; ++i){
    int u, v; cin >> u >> v;
    Grafo[u].push_back(v);
    Grafo[v].push_back(u);
  }

  vector<int> dist(N, -1); dist[0] = 0;
  vector<int> prev(N, -1);
  queue<int> adyacentes; adyacentes.push(0);
  while(!adyacentes.empty()){
    int u = adyacentes.front(); adyacentes.pop();

    for (int v : Grafo[u]){
      if (dist[v] == -1){
        dist[v] = dist[u] + 1;
        prev[v] = u;
        adyacentes.push(v);
      }
    }
  }

  if (dist[N-1] == -1){
    cout << "0 0\n";
    return;
  }

  cout << min(3, dist[N-1] - 1) << ' ' << dist[N-1]-1 << '\n';
  buildPath(prev[N-1], prev);
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}