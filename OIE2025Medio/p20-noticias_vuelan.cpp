#include <iostream>
#include <vector>

using namespace std;

struct UFDS {
  vector<int> p;

  UFDS(int N) : p(N, -1) {};

  int find(int i){
    return (p[i] < 0? i : p[i] = find(p[i]));
  }

  int tam(int i){
    return -p[find(i)];
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);
    if (x == y) return;

    if (p[x] < p[y]) swap(x, y);
    p[y] += p[x]; p[x] = y;
  }
};

bool solve(){
  int V, A; cin >> V >> A;
  if (!cin) return false;

  UFDS Conexiones(V+1);

  for (int i=0; i<A; ++i){
    int tam; cin >> tam;
    int og;
    if (tam) cin >> og;
    for (int j=1; j<tam; ++j){
      int actual; cin >> actual;
      Conexiones.merge(og, actual);
    }
  }

  cout << Conexiones.tam(1);
  for (int i=2; i<=V; ++i){
    cout  << ' ' << Conexiones.tam(i);
  }
  cout << '\n';

  return true;
}

int main(){
  while(solve());
  return 0;
}