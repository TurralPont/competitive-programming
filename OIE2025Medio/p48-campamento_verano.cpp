#include <iostream>
#include <vector>

using namespace std;

struct UFDS {
  vector<int> p, groupPoints;
  int camps;

  UFDS(int N) : p(N+1, -1), groupPoints(N+1,0), camps(N) {};

  int find(int i){
    return (p[i] < 0 ? i : find(p[i]));
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);
    if (x==y) return;

    if (p[x] < p[y]) swap(x,y);

    groupPoints[x] -= groupPoints[y];

    p[y] += p[x];
    p[x] = y;
  }

  int getPoints(int i){
    int total = 0;
    int actual = i;

    while(actual > 0){
      total += groupPoints[actual];
      actual = p[actual];
    }

    return total;
  }

  void sumPoints(int i, int v){
    int x = find(i);
    groupPoints[x] += v;
  }

};

void solve(){
  int N, M; cin >> N >> M;
  UFDS Campamento(N);

  for(int i=0; i<M; ++i){
    char comando; cin >> comando;
    if (comando == 'U'){
      int a, b; cin >> a >> b;
      Campamento.merge(a,b);
    } else if (comando == 'S'){
      int a, v; cin >> a >> v;
      Campamento.sumPoints(a, v);
    } else {
      int a; cin >> a;
      cout << Campamento.getPoints(a) << '\n';
    }
  }

  cout << "---\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}