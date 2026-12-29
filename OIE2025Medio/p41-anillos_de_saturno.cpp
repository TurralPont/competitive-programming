#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

#define pii pair<int,int>
#define vi vector<int>

const int INF = 1e9;

int distAngs(int a, int b){
  return min(abs(b-a), 360 - abs(b-a));
}

void solve(){
  int A, T; cin >> A >> T;

  vector<vector<pair<int, int> > > Tuneles(A+1); // angulo - sube?
  for (int i=0; i<T; ++i){
    int id, ang; cin >> id >> ang;
    Tuneles[id].push_back(make_pair(ang, 1)); // 1 sube, -1 baja
    Tuneles[id+1].push_back(make_pair(ang, -1));
  }

  vector<int> velocidades(A); 
  for (int & x : velocidades) cin >> x;

  int d, g, D, G; cin >> d >> g >> D >> G;
  Tuneles[D].push_back(pii(G, 0));

  vector<vector<int> > dist(A+1, vector<int>(360, INF));
  dist[d][g] = 0;

  priority_queue<pair<int, pii>, vector<pair<int, pii> >, greater<pair<int, pii> > > pq;
  pq.push(pair<int,pii>(0, pii(d, g)));

  // dijkstra y recorres los tuneles del anillo, subiendo/bajando el anillo segun el caso

  while(!pq.empty()){
    pair<int, pii> tp = pq.top(); pq.pop();
    int coste = tp.first;
    int anillo = tp.second.first, angulo = tp.second.second;

    if (coste > dist[anillo][angulo]) continue;

    for (pii par : Tuneles[anillo]){
      int newAng = par.first, direccion = par.second;
      int tardar = coste + distAngs(angulo, newAng)*velocidades[anillo-1];

      if (tardar < dist[anillo+direccion][newAng]){
        dist[anillo+direccion][newAng] = tardar;
        pq.push(pair<int, pii>(tardar, pii(anillo+direccion, newAng)));
      }
    } 
  }

  if (dist[D][G] == INF) cout << "IMPOSIBLE\n";
  else cout << dist[D][G] << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}