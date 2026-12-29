#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>

using namespace std;

// 2h at the pool thinking about this (music distracts a lot)

#define pi pair<int,int>

// Small To Large to merge map<int,int> to reduce time O(N^2) -> O(N log N) 

void DFS_sz(int i, int p, vector<vector<int> > & Grafo, vector<int> & sz){
  sz[i] = 1;
  for (int v : Grafo[i]){
    if (v == p) continue;
    DFS_sz(v, i, Grafo, sz);
    sz[i] += sz[v];
  }
}

void DFS(int i, int p, vector<int> & val, unordered_map<int,int> & times, vector<pi> & superior, vector<pi> & sorted, int N, vector<vector<int> > & Grafo, vector<int> & sz){
  int heavy = -1, maxSz = -1;

  for (int v : Grafo[i]){
    if (v == p) continue;
    if (sz[v] > maxSz){
      maxSz = sz[v];
      heavy = v;
    }
  }

  if (heavy != -1){
    DFS(heavy, i, val, times, superior, sorted, N, Grafo, sz);
  }

  for (int v : Grafo[i]){
    if (v == p || v == heavy) continue;

    unordered_map<int,int> aux;
    DFS(v, i, val, aux, superior, sorted, N, Grafo, sz);

    for (pi par : aux){
      times[par.first] += par.second;
    }
  }

  times[val[i]]++;

  vector<pi>::iterator it = lower_bound(sorted.begin(), sorted.end(), pi(val[i], N+1));
  int nextVal = (it == sorted.end() ? 0 : (*it).first);

  superior[i] = pi(times[nextVal], nextVal);
}

void solve(){
  int N; cin >> N;

  vector<int> val(N+1);
  vector<pi> sorted(N);
  for (int i=0; i<N; ++i){
    int v; cin >> v;
    val[i+1] = v;
    sorted[i] = pi(v, i+1);
  }
  sort(sorted.begin(), sorted.end());

  vector<vector<int> > Grafo(N+1);
  for (int i=0; i<N-1; ++i){
    int u, v; cin >> u >> v;

    Grafo[u].push_back(v);
    Grafo[v].push_back(u);
  }

  vector<int> sz(N+1, 0);
  DFS_sz(1, -1, Grafo, sz);

  unordered_map<int, int> times;
  vector<pi> superior(N+1);
  DFS(1, -1, val, times, superior, sorted, N, Grafo, sz);

  for (int i=N-1; i>=0; --i){
    int v = sorted[i].second;

    if (superior[v].second == 0) continue;

    if (superior[v].first != times[superior[v].second]){
      cout << v << '\n';
      return;
    }
  }

  cout << "0\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T; 
  while(T--) solve();
  return 0;
}
