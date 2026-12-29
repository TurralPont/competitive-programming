#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

inline int L(int n) { 
  return 2 * n; 
};
inline int R(int n) { 
  return 2 * n + 1; 
};

int log2_ceil(int n){
  return 63  - __builtin_clzll(n) + (__builtin_popcountll(n) != 1);
}

struct segment_tree {
  int N, numElements;
  vector<int> st, lazy;

  segment_tree(int sz) : numElements(sz) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, INF);
    lazy.assign(2*N, 0);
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

    st[node] = min(st[L(node)], st[R(node)]);
  }

  void update(int a, int b, int val){
    update(1, 0, N-1, a, b, val);
  }

  int query(int node, int l, int r, int a, int b){
    if (b < l || r < a) return 0;

    if (lazy[node] != 0) push_down(node);

    if (a <= l && r <= b){
      return st[node];
    }

    int m = (l+r)/2;
    int res = INF;
    if (a <= m){
      res = min(res, query(L(node), l, m, a, b));
    }
    if (b >= m+1){
      res = min(res, query(R(node), m+1, r, a, b));
    }

    return res;
  }

  int query(int a, int b){
    return query(1, 0, N-1, a, b);
  }

  void print(){
    for (int i=0; i<numElements; ++i){
      cout << query(i, i) << ' ';
    }
    cout << '\n';
  }
};

void solve(){
  int N; cin >> N;

  vector<pi> pots(N); 
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    pots[i] = pi(x, i);
  }
  sort(pots.rbegin(), pots.rend());

  segment_tree ST(N);

  int res = 0;
  for (int i=0; i<N; ++i){
    int a = pots[i].first, ix = pots[i].second;

    if (ST.query(ix, N-1) + a >= 0){
      ++res;
      ST.update(ix, N-1, a);
    }
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}