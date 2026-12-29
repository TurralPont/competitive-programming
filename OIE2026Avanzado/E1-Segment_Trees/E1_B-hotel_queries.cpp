// hotels update + query in one function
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
  vector<int> v, seg;

  segment_tree(vector<int> a) : v(a), numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    seg.assign(2*N, 0);
    for (int i=0; i<numElements; ++i) seg[N+i] = v[i];

    for (int i = N-1; i>=1; --i) seg[i] = max(seg[L(i)], seg[R(i)]);
  }

  int query(int node, int l, int r, int val){
    if (l == r) {
      seg[node] -= val;
      return l;
    }

    int m = (l+r)/2;
    int res;
    if (seg[L(node)] >= val){
      res = query(L(node), l, m, val);
    } else {
      res = query(R(node), m+1, r, val);
    }

    seg[node] = max(seg[L(node)], seg[R(node)]);
    return res;
  }

  int query(int val){
    return (seg[1] < val ? 0 : query(1, 0, N-1, val) + 1);
  }
};

void solve(){
  int N, M; cin >> N >> M;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  segment_tree Seg(a);

  vector<int> b(M);
  for (int & x : b) cin >> x;

  for (int i=0; i<M; ++i){
    cout << Seg.query(b[i]);
    cout << (i == M-1 ? '\n' : ' ');
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}