#include <iostream>
#include <map>

using namespace std;

#define int long long

struct fenwick_tree_map {
  int N;
  map<int, map<int,int> > BIT; // un BIT para cada x_i

  fenwick_tree_map(int _N) : N(_N) {}

  void add(int i, int j, int val){ // aumenta la frecuencia de i en el tiempo j
    while (j < N){
      BIT[i][j] += val;

      j = (j | (j+1)); // 0 index-based >>>>
    }
  }

  int sum(int i, int j){
    int res = 0;
    while (j >= 0){
      res += BIT[i][j];

      j = (j & (j+1)) - 1;
    }

    return res;
  }
};

const int MAX = 1e9+1;

void solve(){
  int Q; cin >> Q;

  fenwick_tree_map Queries(MAX);
  while (Q--){
    int a, t, x; cin >> a >> t >> x;

    if (a == 1){
      Queries.add(x, t, +1);
    } else if (a == 2){
      Queries.add(x, t, -1);
    } else {
      cout << Queries.sum(x, t) << '\n';
    }
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}