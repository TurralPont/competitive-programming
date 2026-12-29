#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > Graph(N+1);
  vector<int> inEdges(N+1, 0);
  for (int i=0; i<M; ++i){
    int a, b; cin >> a >> b;

    Graph[a].push_back(b);
    inEdges[b]++;
  }
  
  queue<int> adyacentes;
  for (int i=1; i<=N; ++i) {
    if (inEdges[i] == 0){
      adyacentes.push(i);
    }
  }

  vector<int> toposort;
  while (!adyacentes.empty()){
    int u = adyacentes.front(); adyacentes.pop();
    toposort.push_back(u);

    for (int v : Graph[u]){
      if (inEdges[v] == 0) continue;

      --inEdges[v];
      if (inEdges[v] == 0) adyacentes.push(v);
    }
  }

  if (toposort.size() != N){
    cout << "IMPOSSIBLE\n";
  } else {
    for (int n : toposort) cout << n << ' ';
    cout << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}