#include <iostream>
#include <vector>

using namespace std;

#define int long long

int log2_ceil(int n){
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
  vector<int> st, lazy;
  vector<bool> isSetting; // isSetting_i -> wether lazy_i refers to change to x (true) or add x (false)

  segment_tree(vector<int> a) : numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, 0);
    lazy.assign(2*N, 0);
    isSetting.assign(2*N, false);

    for (int i=0; i<numElements; ++i) st[i+N] = a[i];
    for (int i=N-1; i>=1; --i) st[i] = st[L(i)] + st[R(i)];
  }

  void setLazy(int node, int val){
    lazy[node] = val;
    isSetting[node] = true;
  }

  void addLazy(int node, int val){
    lazy[node] += val;
  }

  void push_down(int node, int l, int r){
    if (lazy[node] == 0 && !isSetting[node]) return;

    int lz = lazy[node];
    if (node < N){
      if (isSetting[node]){
        setLazy(L(node), lz);
        setLazy(R(node), lz);
      } else {
        addLazy(L(node), lz);
        addLazy(R(node), lz);
      }
    }

    st[node] = (!isSetting[node]) * st[node] + (r-l+1) * lz;

    lazy[node] = 0;
    isSetting[node] = false;
  }

  void update(int node, int l, int r, int a, int b, int val, bool set){
    push_down(node, l, r);

    if (r < a || b < l) return;

    if (a <= l && r <= b){
      if (set){
        setLazy(node, val);
      } else {
        addLazy(node, val);
      }

      push_down(node, l, r);
      return;
    }

    int m = (l+r)/2;
    update(L(node), l, m, a, b, val, set);
    update(R(node), m+1, r, a, b, val, set);

    st[node] = st[L(node)] + st[R(node)];
  }

  void addUpdate(int a, int b, int val){
    update(1, 0, N-1, a, b, val, false);
  }

  void setUpdate(int a, int b, int val){
    update(1, 0, N-1, a, b, val, true);
  }

  int query(int node, int l, int r, int a, int b){
    if (b < l || r < a) return 0;

    push_down(node, l, r);

    if (a <= l && r <= b) {
      return st[node];
    }

    int m = (l+r)/2;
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
    return query(1, 0, N-1, a, b);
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
      int a, b, x; cin >> a >> b >> x;
      --a; --b;

      Seg.addUpdate(a, b, x);
    } else if (ty == 2){
      int a, b, x; cin >> a >> b >> x;
      --a; --b;

      Seg.setUpdate(a, b, x);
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