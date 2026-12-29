#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

int log2_ceil(int n){
  return 63  - __builtin_clzll(n) + (__builtin_popcountll(n) != 1);
}

inline int L(int node){
  return node * 2;
}
inline int R(int node){
  return node * 2 + 1;
}

struct segment_tree {
  int numElements, N;
  vector<int> v, lazy;

  segment_tree(vector<int> a) : v(a), numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    lazy.assign(2*N, 0);
    for (int i=0; i<numElements; ++i) lazy[N+i] = v[i];
  }

  void push_down(int node){
    lazy[L(node)] += lazy[node];
    lazy[R(node)] += lazy[node];

    lazy[node] = 0;
  }

  int query(int pos){
    int node = 1, l=0, r = N-1, mid;
    while(l < r){
      mid = (l+r)/2;

      push_down(node);

      if (pos <= mid){
        node = L(node);
        r = mid;
      } else {
        node = R(node);
        l = mid+1;
      }
    }

    return lazy[node]; // node = N+pos
  }

  void update(int node, int l, int r, int a, int b, int val){
    if (r < a || b < l) return;

    if (a <= l && r <= b){
      lazy[node] += val;
      return;
    }
    
    int m = (l+r)/2;
    if (a <= m){
      update(L(node), l, m, a, b, val);
    }
    if (m <= b){
      update(R(node), m+1, r, a, b, val);
    }
  }

  void update(int a, int b, int val){
    update(1, 0, N-1, a, b, val);
  }
};

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  segment_tree Seg(a);
  while(Q--){
    int t; cin >> t;
    if (t == 1){
      int a, b, u; cin >> a >> b >> u;
      --a; --b;

      Seg.update(a,b,u);
    } else {
      int k; cin >> k; --k;

      cout << Seg.query(k) << '\n';
    }
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}