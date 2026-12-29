#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

int main(){
  int N, M; cin >> N >> M;

  vector<int> pesos(N);
  for (int & x : pesos) cin >> x;
  sort(pesos.rbegin(), pesos.rend());

  vector<bool> disponible(M, true);
  vector<pi> repartidores(M);
  for (pi &x : repartidores){
    int c, p; cin >> c >> p;
    x = pi(p, c);
  }
  sort(repartidores.rbegin(), repartidores.rend());

  long long total=0;

  for (int i=0; i<N; ++i){
    int peso = pesos[i];
    int minimoCoste = 1e9;
    int posRepartidor = -1;
    for (int j=0; repartidores[j].first >= peso; ++j){
      if (minimoCoste > repartidores[j].second && disponible[j]){
        minimoCoste = repartidores[j].second;
        posRepartidor = j;
      }
    }

    total += minimoCoste;

    if (posRepartidor == -1){
      cout << "Imposible\n";
      return 0;
    }

    disponible[posRepartidor] = false;
  }

  cout << total << '\n';
  return 0;
}