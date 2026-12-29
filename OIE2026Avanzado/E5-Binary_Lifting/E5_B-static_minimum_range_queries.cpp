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

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int lg2N = log2_ceil(N);
  vector<vector<int> > RMQ(N, vector<int>(lg2N+1));
  for (int i=0; i<N; ++i){
    RMQ[i][0] = a[i];
  }
  for (int k=1; k<=lg2N; ++k){
    for (int i=0; i+(1 << (k-1))<N; ++i){
      RMQ[i][k] = min(RMQ[i][k-1], RMQ[i + (1 << (k-1))][k-1]);
    }
  }

  while (Q--){
    int l, r; cin >> l >> r;
    --l; --r;

    int d = r-l+1;
    int lg2d = log2_floor(d);
    int res = min(RMQ[l][lg2d], RMQ[r - (1 << lg2d) + 1][lg2d]);

    cout << res << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}