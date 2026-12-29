#include <iostream>
#include <vector>
#include <set>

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
  vector<int> st, lazy;

  segment_tree(vector<int> a) : numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, 0);
    lazy.assign(2*N, 0);

    for (int i=0; i<numElements; ++i) st[i+N] = a[i];

    for (int i=N-1; i>=1; --i) st[i] = st[L(i)] + st[R(i)];
  }

  void push_down(int node, int l, int r){
    if (node < N){
      lazy[L(node)] += lazy[node];  
      lazy[R(node)] += lazy[node];
    }

    st[node] += lazy[node] * (r-l+1);
    lazy[node] = 0;
  }

  void update(int node, int l, int r, int a, int b, int val){
    push_down(node, l, r);

    if (b < l || r < a) return;

    if (a <= l && r <= b) {
      lazy[node] += val;
      push_down(node, l, r);
      return;
    }

    int m = (l+r)/2;
    update(L(node), l, m, a, b, val);
    update(R(node), m+1, r, a, b, val);

    st[node] = st[L(node)] + st[R(node)];
  }

  void update(int a, int b, int k){
    update(1, 0, N-1, a, b, k);
  }

  int query(int node, int l, int r, int a, int b){
    if (b < l || r < a) return -INF;

    if (lazy[node] != 0) push_down(node, l, r);

    if (a <= l && r <= b){
      return st[node];
    }

    int m = (l+r)/2;
    int res = 0;
    if (a <= m){
      res += query(L(node), l, m, a, b);
    }
    if (b >= m+1){
      res += query(R(node), m+1, r, a, b);
    }

    return res;
  }

  int query(int a, int b){
    if (a < 0 || b < 0 || b < a) return 0;

    return query(1, 0, N-1, a, b);
  }

  int getDiff(int a){
    return query(a,a) - query(0, a-1);
  }
};

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  set<int> solutions;
  int sum = a[0];
  for (int i=1; i<N; ++i){
    if (a[i] >= sum){
      solutions.insert(i);
    }
    sum += a[i];
  }

  segment_tree Seg(a);
  while(Q--){
    int a, b, k; cin >> a >> b >> k;
    --a; --b;

    Seg.update(a,b,k);

    if (a > 0 && Seg.getDiff(a) >= 0){
      solutions.insert(a);
    }

    bool found=false;
    while(!solutions.empty()){
      int pos = *solutions.begin();

      if (Seg.getDiff(pos) >= 0){
        cout << pos+1 << '\n';
        found = true;
        break;;
      } else {
        solutions.erase(solutions.begin());
      }
    }

    if (!found) cout << "-1\n";
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}