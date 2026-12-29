#include <iostream>
#include <vector>

using namespace std;

int log2_floor(int n){
  return 31 - __builtin_clz(n);
}

int log2_ceil(int n){
  return log2_floor(n) + (__builtin_popcount(n) != 1);
}

void solve(){
  int N, Q; cin >> N >> Q;

  int lg = log2_ceil(N);
  vector<vector<int> > p(N+1, vector<int>(lg+1, -1));
  for (int i=2; i<=N; ++i){
    int x; cin >> x;
    p[i][0] = x;
  }

  for (int k = 1; k<=lg; ++k){
    for (int i=1; i<=N; ++i){
      int p1 = p[i][k-1];
      if (p1 == -1) continue;
      int p2 = p[p1][k-1];

      p[i][k] = p2;
    }
  }

  while (Q--){
    int x, k; cin >> x >> k;

    while(k > 0 && x != -1){
      int lg_ = log2_floor(k);
      x = p[x][lg_];
      k -= (1 << lg_);
    }

    cout << x << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}