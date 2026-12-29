#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9; // se podia usar DFS pero ni idea como

struct UFDS {
  vector<int> p;

  UFDS(int V) : p(V+1, -INF) {}

  int find(int i){
    return (p[i] < 0 ? i : p[i] = find(p[i]));
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);

    if (x==y) return;
    if (p[x] < p[y]) swap(x, y);
    p[x] = y;
  }

  void setPaper(int point, int money){
    int x = find(point);
    p[x] = max(p[x], -money);
  }

  int price(int i){
    return -p[find(i)];
  }
};

bool solve(){
  int V, A; cin >> V >> A;
  if (!cin) return false;

  UFDS Ciudad(V);

  for (int i=0; i<A; ++i){
    int u, v; cin >> u >> v;
    Ciudad.merge(u,v);
  }

  int S; cin >> S;
  for (int i=0; i<S; ++i){
    int p, m; cin >> p >> m;
    Ciudad.setPaper(p, m);
  }

  int K; cin >> K;
  for (int i=0; i<K; ++i){
    int punto; cin >> punto;
    int cost = Ciudad.price(punto);
    if (cost == INF){
      cout << "MENUDO MARRON\n";
    } else {
      cout << cost << '\n';
    }
  }

  cout << "---\n";
  return true;
}

int main(){
  while (solve());
  return 0;
}