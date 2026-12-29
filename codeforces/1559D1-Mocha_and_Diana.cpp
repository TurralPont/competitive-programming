#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

struct UFDS {
  int N;
  vector<int> p;

  UFDS(int sz) : N(sz) {
    p.assign(sz+1, -1);
  }

  int find(int i){
    return (p[i] < 0 ? i : p[i] = find(p[i]));
  }

  bool related(int i, int j){
    return find(i) == find(j);
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);
    if (x == y) return;

    if (p[x] < p[y]) swap(x, y);

    p[y] += p[x];
    p[x] = y;
  }
};

void solve(){
  int N, M1, M2; cin >> N >> M1 >> M2;

  UFDS A(N), B(N);

  for (int i=0; i<M1; ++i){
    int u, v; cin >> u >> v;
    A.merge(u,v);
  }
  for (int i=0; i<M2; ++i){
    int u, v; cin >> u >> v;
    B.merge(u,v);
  }

  int res = 0;
  vector<pi> edges;
  for (int i=1; i<=N; ++i){
    for (int j=i+1; j<=N; ++j){
      if (!A.related(i,j) && !B.related(i,j)){
        A.merge(i,j);
        B.merge(i,j);

        ++res;
        edges.push_back(pi(i,j));
      }
    }
  }

  cout << res << '\n';
  for (pi par : edges) cout << par.first << ' ' << par.second << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}