#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e18;

int log2_ceil(int n){
  return 63 - __builtin_clzll(n) + (__builtin_popcount(n) != 1);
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

  segment_tree(vector<int> a) : numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, INF);

    for (int i=0; i<numElements; ++i) st[i+N] = a[i];
    for (int i=N-1; i>=1; --i) st[i] = min(st[L(i)], st[R(i)]);
  }

  void update(int pos, int val){
    pos += N;
    st[pos] = val;

    for (int i=pos/2; i>=1; i /= 2){
      st[i] = min(st[L(i)], st[R(i)]);
    }
  }

  int query(int node, int l, int r, int a, int b, int x, int & res){ // the rightest element
    if (b < l || r < a) return 0;

    if (a <= l && r <= b){
      if (st[node] > x){
        res += x * (r-l+1);
        return x;
      } else if (l == r){
        res += x % st[node];
        return x % st[node];
      } 
    }

    int m = (l+r)/2;

    int midX = query(L(node), l, m, a, b, x, res); // I could've just like get st[N+m] but alr
    int right = midX;
    if (b >= m+1){
      right = query(R(node), m+1, r, a, b, midX, res);
    }

    return right;
  }   

  int query(int x){
    int res=0;
    query(1, 0, N-1, 0, numElements-1, x, res);
    return res;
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
      int x; cin >> x;

      cout << Seg.query(x) << '\n';
    } else {
      int pos, val; cin >> pos >> val;
      --pos;

      Seg.update(pos, val);
    }
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}