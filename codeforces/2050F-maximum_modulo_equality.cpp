#include <iostream>
#include <vector>

using namespace std;

int gcd(int a, int b){
  if (b == 0 || a == 0) return max(a,b);

  return gcd(b, a%b);
}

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
  vector<int> st;

  segment_tree(vector<int> a) :  numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, 0);
    for (int i=0; i<numElements; ++i) st[i+N] = a[i];
    for (int i=N-1; i>=1; --i) st[i] = gcd(st[L(i)], st[R(i)]);
  }

  int get(int node, int l, int r, int a, int b){
    if (r < a || b < l) return 0;

    if (a <= l && r <= b){
      return st[node];
    }

    int m = (l+r)/2;
    int res = 0;
    if (a <= m){
      res = gcd(res, get(L(node), l, m, a, b));
    }
    if (m <= b){
      res = gcd(res, get(R(node), m+1, r, a, b));
    }

    return res;
  }

  int get(int a, int b){
    return get(1, 0, N-1, a, b);
  }
};

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<int> b(N-1);
  for (int i=0; i+1<N; ++i){
    b[i] = abs(a[i] - a[i+1]);
  }

  segment_tree ST(b);
  while(Q--){
    int l, r; cin >> l >> r;
    --l; --r;

    cout << ST.get(l, r-1) << ' ';
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}