#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>
#define pii pair<int, pi>

struct UFDS {
  vector<int> p, cheapest;
  int numSets, coste;

  UFDS(int N, vector<int> costes) : p(N+1, -1), cheapest(costes), numSets(N) {
    coste = 0;
    for (int c : cheapest){
      coste+=c;
    }
  }

  int find(int i){
    return (p[i] < 0 ? i : p[i] = find(p[i]));
  }

  bool related(int i, int j){
    return find(i) == find(j);
  }

  int getCheapest(int i){
    return cheapest[find(i)];
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);

    if (x == y) return;
    numSets--;

    if (p[x] < p[y]) std::swap(x,y);

    p[y] += p[x];
    p[x] = y;
    coste -= max(cheapest[y], cheapest[x]);
    cheapest[y] = min(cheapest[y], cheapest[x]);
  }
};

bool solve(){
  int N, M; cin >> N >> M;
  if (N==0) return false;

  vector<pii> carreteras(M);
  vector<int> costes(N+1); costes[0] = 0;
  for (int i=0; i<N; ++i){
    cin >> costes[i+1];
  }

  UFDS Ciudad(N, costes);

  for (int i=0; i<M; ++i){
    int u, v, w; cin >> u >> v >> w;
    carreteras[i] = pii(w, pi(u,v));
  }

  sort(carreteras.begin(), carreteras.end());

  for (int i=0; i<M && Ciudad.numSets > 1; ++i){
    int u = carreteras[i].second.first, v = carreteras[i].second.second;
    int w = carreteras[i].first;
    if (!Ciudad.related(u, v) && max(Ciudad.getCheapest(u), Ciudad.getCheapest(v)) > w){ // u + v > w + min(u,v)
      Ciudad.coste += w;
      Ciudad.merge(u,v);
    }
  }

  cout << Ciudad.coste << ' ' << Ciudad.numSets << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}