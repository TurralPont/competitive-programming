#include <iostream>
#include <string>
#include <map>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N; cin >> N;
  map<string, pi> libros;

  for (int i=0; i<N; ++i){
    string codigo; int precio, unidades;
    cin >> codigo >> precio >> unidades;

    libros[codigo] = pi(precio, unidades);
  }

  int Q; cin >> Q;
  int ganancias = 0;
  for (int i=0; i<Q; ++i){
    string libro; int units;
    cin >> libro >> units;

    if(libros[libro].second >= units){
      libros[libro].second -= units; 
      ganancias += libros[libro].first * units;
    } else {
      for (int j=i+1; j<Q; ++j){
        cin >> libro >> units;
      }
      cout << "No se puede completar\n";
      return;
    }
  }

  cout << ganancias << '\n';
  for (pair<string,pi> par : libros){
    cout << par.first << ' ' << par.second.second << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  
  solve();
  return 0;
}