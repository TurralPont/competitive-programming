#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>
#define pii pair<int, pi>

struct UFDS {
  vector<int> p;

  UFDS(int N) : p(N, -1) {}

  int find(int i){
    return (p[i] < 0 ? i : p[i] = find(p[i]));
  }

  bool related(int i, int j){
    return find(i) == find(j);
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);
    
    if (x == y) return;
    if (p[x] < p[y]) swap(x,y);

    p[y] += p[x];
    p[x] = y;
  }
};

bool solve(){
  int N, M; cin >> N >> M;
  if (!cin) return false;

  UFDS MST(N+1);
  vector<pii> Cueva(M);

  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;
    Cueva[i] = pii(w, pi(u,v));
  }
  sort(Cueva.begin(), Cueva.end());

  int O, D; cin >> O >> D;

  if (O==D){
    cout << "0\n";
    return true;
  }

  for (int i=0; i<M; ++i){
    int u = Cueva[i].second.first, v = Cueva[i].second.second;

    if (!MST.related(u, v)){
      MST.merge(u,v);
    }

    if (MST.related(O, D)){
      cout << Cueva[i].first << '\n';
      return true;
    }
  }

  cout << "IMPOSIBLE\n";
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}