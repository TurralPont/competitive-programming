#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int DFS(int i, vector<int> & key, vector<int> & d){ // para los caminos sueltos que llevan al ciclo
  if (d[i] != -1) return d[i];

  return d[i] = DFS(key[i], key, d) + 1; 
}

void markCicle(vector<int> & key, vector<int> & d, int N){ // hacemos primero el ciclo
  int rt=0;
  vector<int> visited(N,-1);
  int l = 1;
  while(visited[rt] == -1){
    visited[rt] = l++; 
    rt = key[rt];
  }
  
  int len = l - visited[rt];

  d[rt] = len;
  int node=key[rt];
  while(node != rt){
    d[node] = len;
    node = key[node];
  }
}

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  vector<int> key(N);
  for (int & x : key) cin >> x;

  vector<int> d(N, -1);
  markCicle(key, d, N);

  cout << DFS(0, key, d);
  for (int i=1; i<N; ++i) cout << ' ' << DFS(i, key, d);
  cout << '\n';

  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}