#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

pi operator+(pi a, pi b){
  return pi(a.first + b.first, a.second + b.second);
}

inline int log2_ceil(int n){
  return 63 - __builtin_clzll(n) + (__builtin_popcountll(n) != 1);
}

inline int L(int node){
  return 2*node;
}

inline int R(int node){
  return 2*node + 1;
}

struct segment_tree {
  int numElements, N;
  vector<int> st;
  vector<pi> lazy;

  segment_tree(vector<int> a) : numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, 0);
    lazy.assign(2*N, pi(0,0));

    for (int i=0; i<numElements; ++i) st[i+N] = a[i];
    for (int i=N-1; i>=1; --i) st[i] = st[L(i)] + st[R(i)];
  }

  void addPending(int node, pi lz){
    lazy[node] = lazy[node] + lz;
  }

  void push_down(int node, int l, int r){
    if (lazy[node].first == 0) return;

    pi lz = lazy[node];
    int lz1 = lz.first, lz2 = lz.second;

    int m = (l+r)/2;
    if (node < N){
      addPending(L(node), lz);
      addPending(R(node), lz + pi(0, (m - l + 1) * lz1));
    }

    int len = r-l+1;
    st[node] += lz1*(len)*(len+1)/2 + len*lz2;
    lazy[node] = pi(0,0);
  }

  void update(int node, int l, int r, int a, int b){
    push_down(node, l, r);

    if (b < l || r < a) return;

    if (a <= l && r <= b){
      addPending(node, pi(1, l-a));
      push_down(node, l, r);
      return;
    } 

    int m = (l+r)/2;
    update(L(node), l, m, a, b);
    update(R(node), m+1, r, a, b);

    st[node] = st[L(node)] + st[R(node)];
  }

  void update(int a, int b){
    return update(1, 0, N-1, a-1, b-1);
  }

  int query(int node, int l, int r, int a, int b){
    if (b < l || r < a) return 0;

    push_down(node, l, r);

    if (a <= l && r <= b){
      return st[node];
    }

    int m=(l+r)/2;
    int res=0;
    if (a <= m){
      res += query(L(node), l, m, a, b);
    }
    if (b >= m+1){
      res += query(R(node), m+1, r, a, b);
    }

    return res;
  }

  int query(int a, int b){
    return query(1, 0, N-1, a-1, b-1);
  }
};

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  segment_tree Seg(a);
  while(Q--){
    int ty; cin >> ty;

    if (ty == 1){
      int a, b; cin >> a >> b;

      Seg.update(a,b);
    } else {
      int a, b; cin >> a >> b;

      cout << Seg.query(a,b) << '\n';
    }
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}