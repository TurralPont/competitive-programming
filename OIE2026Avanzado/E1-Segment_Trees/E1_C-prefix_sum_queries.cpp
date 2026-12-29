// podemos  que la mejor suma seria la mejor prefix sum [0,b] - sum([0,a))
// entonces es solo segment tree en O(log N) todo por lazy propagation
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
  int N, numElements;
  vector<int> st, lazy, vec;

  segment_tree(vector<int> a) : vec(a), numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, -INF);
    lazy.assign(2*N, 0);

    for (int i=1; i<numElements; ++i) a[i] += a[i-1];
    for (int i=0; i<numElements; ++i) st[i+N] = a[i];

    for (int i=N-1; i>=1; --i) st[i] = max(st[L(i)], st[R(i)]);
  }

  void push_down(int node){
    if (node < N){
      lazy[L(node)] += lazy[node];  
      lazy[R(node)] += lazy[node];
    }

    st[node] += lazy[node];
    lazy[node] = 0;
  }

  void update(int node, int l, int r, int a, int b, int val){
    push_down(node);

    if (b < l || r < a) return;

    if (a <= l && r <= b) {
      lazy[node] += val;
      push_down(node);
      return;
    }

    int m = (l+r)/2;
    update(L(node), l, m, a, b, val);
    update(R(node), m+1, r, a, b, val);

    st[node] = max(st[L(node)], st[R(node)]);
  }

  void update(int pos, int val){
    int dif = val - vec[pos];
    vec[pos] = val;

    update(1, 0, N-1, pos, numElements-1, dif);
  }

  int query(int node, int l, int r, int a, int b){
    if (b < l || r < a) return -INF;

    if (lazy[node] != 0) push_down(node);

    if (a <= l && r <= b){
      return st[node];
    }

    int m = (l+r)/2;
    int res = -INF;
    if (a <= m){
      res = max(res, query(L(node), l, m, a, b));
    }
    if (b >= m+1){
      res = max(res, query(R(node), m+1, r, a, b));
    }

    return res;
  }

  int query(int a, int b){
    return max(0LL, query(1, 0, N-1, a, b) - (a > 0 ? query(1, 0, N-1, a-1, a-1) : 0));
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
      int pos, val; cin >> pos >> val;
      --pos;

      Seg.update(pos, val);
    } else {
      int a, b; cin >> a >> b; 
      --a; --b;

      cout << Seg.query(a, b) << '\n';
    }
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}