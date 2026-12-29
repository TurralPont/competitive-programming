#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <queue>
#include <set>

using namespace std;

const int INF = 1e9;

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  vector<set<int> > peliculas(N, set<int>());
  map<string, vector<int> > actores;

  for (int i=0; i<N; ++i){
    string pelicula; cin >> pelicula;
    int K; cin >> K;
    for (int j=0; j<K; ++j){
      string nombre; cin >> nombre;
      actores[nombre].push_back(i);
      for (int peli : actores[nombre]){
        peliculas[i].insert(peli);
        peliculas[peli].insert(i);
      }
    }
  }

  vector<int> numeroBacon(N, INF);

  queue<int> adyacentes;
  for (int i : actores["KevinBacon"]){
    numeroBacon[i] = 1;
    adyacentes.push(i);
  }

  while(!adyacentes.empty()){
    int u = adyacentes.front(); adyacentes.pop();

    for (int pelicula : peliculas[u]){
      if (numeroBacon[pelicula] == INF){
        numeroBacon[pelicula] = numeroBacon[u] + 1;
        adyacentes.push(pelicula);
      } 
    }
  }

  int K; cin >> K;
  for (int i=0; i<K; ++i){
    string actor; cin >> actor;

    if (actor == "KevinBacon"){
      cout << "KevinBacon 0\n"; 
    } else {
      int minNum = INF;

      for (int pelicula : actores[actor]){
        minNum = min(minNum, numeroBacon[pelicula]);
      }
      cout << actor << ' ';
      if (minNum!=INF) cout << minNum << '\n';
      else cout << "INF\n";
    }
  }

  cout << "---\n";
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}