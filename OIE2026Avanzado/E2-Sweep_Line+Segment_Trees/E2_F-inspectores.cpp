#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>
#define pii pair<int,pi>

const int INF = 1e9+1;

int log2_ceil(int n){
  return 31 - __builtin_clz(n) + (__builtin_popcount(n) != 1);
}

inline int L(int n){
  return 2*n;
}

inline int R(int n){
  return 2*n+1;
}

struct segment_tree {
  int N, numElements;
  vector<int> st, lazy;

  segment_tree(int sz) : numElements(sz) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, INF);
    lazy.assign(2*N, 0);

    for (int i=0; i<numElements; ++i) st[i+N] = 0;
    for (int i=N-1; i>=1; --i) st[i] = min(st[L(i)], st[R(i)]);
  }

  void pushDown(int node){
    if (lazy[node] == 0) return;

    if (node < N){
      lazy[L(node)] += lazy[node];
      lazy[R(node)] += lazy[node];
    }

    st[node] += lazy[node];
    lazy[node] = 0;
  }

  int query(int node, int l, int r, int a, int b){
    if (b < l || r < a) return INF;

    pushDown(node);

    if (a <= l && r <= b) {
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

  void update(int node, int l, int r, int a, int b, int val){
    pushDown(node);

    if (b < l || r < a) return;

    if (a <= l && r <= b){
      lazy[node] += val;
      pushDown(node);

      return;
    }

    int m = (l+r)/2;
    update(L(node), l, m, a, b, val);
    update(R(node), m+1, r, a, b, val);

    st[node] = min(st[L(node)], st[R(node)]);
  }

  void update(int pos, int val){
    update(1, 0, N-1, pos, numElements-1, val);
  }
};

void solve(){
  int N, Q; cin >> N >> Q;

  vector<vector<pi> > add(N+1);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    add[i].push_back(pi(0, x));
    add[i+1].push_back(pi(0, -x));
  }

  int invs=0;
  vector<vector<pii> > queries(N+1);
  segment_tree ST(Q+1);

  for (int i=0; i<Q; ++i){
    char t; cin >> t;

    if (t == 'C'){
      int l, r, x; cin >> l >> r >> x;
      --l; --r;

      add[l].push_back(pi(i, x));
      add[r+1].push_back(pi(i, -x));
    } else if (t == 'I'){
      int h; cin >> h;
      --h;

      queries[h].push_back(pii(i,pi(0,0)));
    } else if (t == 'F') {
      int h; cin >> h;
      --h;

      queries[h].back().second = pi(i, invs);
      ++invs;
    }
  }

  vector<int> res(invs);
  for (int i=0; i<N; ++i){
    for (pi par : add[i]){
      int pos = par.first, val = par.second;
      ST.update(pos, val);
    }

    for (pii tpar : queries[i]){
      int a = tpar.first, b = tpar.second.first, ind = tpar.second.second;

      res[ind] = ST.query(a, b);
    }
  }

  for (int n : res) cout << n << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}