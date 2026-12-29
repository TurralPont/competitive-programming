#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define pi pair<int,int>

vector<bool> visited;
vector<bool> color;
vector<vector<int> > Graph;
bool bipartite;

void DFS(int i, bool prev){
  if (visited[i]) {
    if (color[i] == prev){
      bipartite = false;
    }
    return;
  } else if (!bipartite) return;

  visited[i] = true;
  color[i] = !prev;

  for (int p : Graph[i]){
    DFS(p, !prev);
  }
}

void solve(){
  int N; cin >> N;
  vector<pi> fichas(N);
  Graph.assign(N+1, vector<int>());
  visited.assign(N+1, false);
  color.resize(N+1);
  bipartite=true;

  map<int,int> mp;
  
  for (int i=0; i<N; ++i){
    int a, b; cin >> a >> b;
    if (a == b) bipartite = false;

    fichas[i] = pi(a,b);
    mp[a]++; mp[b]++;
  } 
  
  if (!bipartite){
    cout << "NO\n";
    return;
  }

  for (pi par : mp){
    if (par.second != 2){
      cout << "NO\n";
      return;
    }
  }

  for (pi arista : fichas){
    Graph[arista.first].push_back(arista.second);
    Graph[arista.second].push_back(arista.first);
  }
 
  for (int i=0; i<N; ++i){
    if (!visited[i]){
      DFS(i, false);
    }
  }

  cout << (bipartite ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}