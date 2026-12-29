#include <iostream>
#include <vector>
#include <string>
#include <cassert>

using namespace std;

inline int IZ(int i){
  return i*2;
}
inline int DC(int i){
  return i*2 + 1;
}

struct segment_tree {
  int N; 
  vector<int> st;

  segment_tree(int siz) : N(siz), st(4*siz, 0) {};

  int get(int a, int b){
    return get(1, 0, N-1, a, b);
  }

  int get(int node, int l, int r, int a, int b){
    assert(a <= r && b >= l);

    if (a <= l && r <= b){
      return st[node];
    }

    int m = (l+r) / 2;
    int sum = 0;
    if (a <= m){
      sum += get(IZ(node), l, m, a, b);
    } 
    if (b >= m+1){
      sum += get(DC(node), m+1, r, a, b);
    }

    return sum;
  }

  void put(int pos, int val){
    put(1, 0, N-1, pos, val);
  }

  void put(int node, int l, int r, int pos, int val){
    assert(l <= pos && pos <= r);

    if (l == r){
      st[node] = val;
      return;
    }

    int m = (l+r) / 2;
    if (pos <= m){
      put(IZ(node), l, m, pos, val);
    } else {
      put(DC(node), m+1, r, pos, val);
    }

    st[node] = st[IZ(node)] + st[DC(node)];
  }
};

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  segment_tree ST(N);

  for (int i=0; i<N; ++i){
    int n; cin >> n;
    ST.put(i, n);
  }

  string Q; cin >> Q;
  while(Q!="FIN"){
    if (Q == "S"){
      int p, v; cin >> p >> v;
      ST.put(p-1, v);
    } else if (Q == "M"){
      int a, b; cin >> a >> b;
      cout << ST.get(a-1, b-1) << '\n';
    }

    cin >> Q;
  }

  cout << "---\n";
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}