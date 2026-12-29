#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>
#define pii pair<int, pi>


struct UFDS {
  int numSets;
  vector<int> p;

  UFDS(int N) : p(N+1, -1), numSets(N) {}

  int find(int i){
    return (p[i] < 0 ? i : p[i] = find(p[i]));
  }

  bool related(int i, int j){
    return find(i) == find(j);
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);

    if (x == y) return;
    numSets--;

    if (p[x] < p[y]) swap(x,y);

    p[y] += p[x];
    p[x] = y;
  }
};

bool solve(){
  int N, M; cin >> N >> M;
  if (!cin) return false;

  vector<pii> carreteras(M);
  UFDS Ciudad(N);

  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;
    carreteras[i] = pii(w, pi(u,v));
  }

  sort(carreteras.begin(), carreteras.end());
  int maxCost = 0;
  for (int i=0; i<M && Ciudad.numSets > 1; ++i){
    int u = carreteras[i].second.first, v = carreteras[i].second.second;
    if (!Ciudad.related(u, v)){
      maxCost = carreteras[i].first;
      Ciudad.merge(u,v);
    }
  }

  if (Ciudad.numSets > 1) cout << "Imposible\n";
  else cout << maxCost << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}