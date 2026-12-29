#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int P, Z, C, G; cin >> P >> Z >> C >> G;
  if (!cin) return false;

  vector<int> p(P), z(Z), c(C), g(G);
  for (int & x : p) cin >> x;
  for (int & x : z) cin >> x;
  for (int & x : c) cin >> x;
  for (int & x : g) cin >> x;

  vector<int> p_z(P, -1), c2(C, 0);
  vector<vector<int> > p_c(P, vector<int>());
  for (int i=0; i<P; ++i){
    int zapato; cin >> zapato;
    
    while(zapato != 0){
      p_z[i] = max(p_z[i], z[zapato-1]);

      cin >> zapato;
    }

    int camiseta; cin >> camiseta;
    while(camiseta != 0){
      p_c[i].push_back(camiseta-1);

      cin >> camiseta;
    }
  }

  for (int i=0; i<G; ++i){
    int camiseta; cin >> camiseta;
    
    while(camiseta != 0){
      --camiseta;
      c2[camiseta] = max(c2[camiseta], g[i]);

      cin >> camiseta;
    }
  }

  int maxPts = 0;
  for (int i=0; i<P; ++i){
    int actual = p_z[i] + p[i];

    if (p_z[i] < 0) continue;

    int bestCG = -1;
    for (int camiseta : p_c[i]){
      int combo = c[camiseta] + c2[camiseta];

      bestCG = max(combo, bestCG);
    }

    if (bestCG < 0) continue;

    maxPts = max(maxPts, actual + bestCG);
  }

  cout << maxPts << '\n';
  return true;
}

int main(){
  while(solve());
  return 0;
}