#include <iostream>
#include <deque>
#include <set>
#include <map>

using namespace std;

void solve(){
  int N; cin >> N;
  deque<int> camisetas;
  set<int> unicos;
  map<int, set<int> > posiciones;

  int left=-1, right=N; // "rend() y end()"
  for (int i=0; i<N; i++){
    int color; cin >> color;
    camisetas.push_back(color);
    set<int> & pos = posiciones[color];
    if (pos.empty()){
      unicos.insert(i);
    } else if (pos.size() == 1) {
      unicos.erase(*pos.begin());
    }
    pos.insert(i);
  }
  
  int T; cin >> T;
  for (int i=0; i<T; ++i){
    char funcion; cin >> funcion;
    int color;
    if (funcion == 'I'){
      cin >> color;
      camisetas.push_front(color);
      set<int> & posI = posiciones[color];
      if (posI.size()==1){
        unicos.erase(*posI.begin());
      } else if (posI.empty()){
        unicos.insert(left);
      }
      posI.insert(left);
      --left;
    } else if (funcion == 'D'){
      cin >> color;
      camisetas.push_back(color);
      set<int> & posD = posiciones[color];
      if (posD.size()==1){
        unicos.erase(*posD.begin());
      } else if (posD.empty()){
        unicos.insert(right);
      }
      posD.insert(right);
      ++right;
    } else if (funcion == 'i'){
      color = camisetas.front();
      camisetas.pop_front();
      ++left;
      set<int> & posi = posiciones[color];
      posi.erase(left);

      if (posi.size()==1){
        unicos.insert(*posi.begin());
      } else if (posi.empty()){
        unicos.erase(left);
      }
    } else if (funcion == 'd'){
      color = camisetas.back();
      camisetas.pop_back();
      --right;
      set<int> & posd = posiciones[color];
      posd.erase(right);

      if (posd.size()==1){
        unicos.insert(*posd.begin());
      } else if (posd.empty()){
        unicos.erase(right);
      }
    } else {
      if (unicos.empty()){
        cout << "NADA INTERESANTE\n";
        continue;
      }
      int difIzq, difDcha;
      difIzq = *unicos.begin() - left;
      difDcha = right - *unicos.rbegin();
      if (difIzq < difDcha){
        cout  << difIzq << " IZQUIERDA\n";
      } else if (difIzq > difDcha){
        cout << difDcha << " DERECHA\n";
      } else {
        cout << difDcha << " CUALQUIERA\n";
      }
    }
  }
  cout << "---\n";
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}