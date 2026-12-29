#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  while(Q--){
    int l, r; cin >> l >> r;
    
    if ((r - l + 1) % 2 != 0){
      cout << "NO\n";
      continue;
    }

    unordered_map<int, bool> parity;
    for (int i=l-1; i<=r-1; ++i){
      parity[a[i]] ^= 1;
    }

    bool okey = true;
    for (pi par : parity){
      if (par.second){
        cout << "NO\n";
        okey = false;
        break;
      }
    }
    if (okey) cout << "YES\n";
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}

/*
#include <iostream>
#include <vector>
#include <unordered_map>
#include <cassert>

using namespace std;

// MLE 
// Memoria -> O(N^2)
// Tiempo -> O(N^2 + Q log N) (CREO)

// Antigua version
// Memoria -> O(N)
// Tiempo -> O(N*Q)

#define pi pair<int,int>

unordered_map<int, bool> operator+(unordered_map<int, bool> a, unordered_map<int, bool> b){
  if (a.size() > b.size()){
    for (pi par : b){
      a[par.first] ^= par.second;
    }
    return a;
  } else {
    for (pi par : a){
      b[par.first] ^= par.second;
    }
    return b;
  }
}

inline int IZ(int i){
  return 2*i;
}
inline int DC(int i){
  return 2*i + 1;
}

struct segment_tree{
  int N;
  vector<unordered_map<int,bool> > ST;

  segment_tree(vector<int> & vec) : N((int)vec.size()), ST(4* (int)vec.size()) {
    init(1, 0, N-1, vec);
  }

  void init(int node, int l, int r, vector<int> & v){
    if (l == r){
      ST[node][v[l]] ^= 1;
      return;
    }

    int m = (l+r) / 2;

    init(IZ(node), l, m, v);
    init(DC(node), m+1, r, v);

    ST[node] = ST[IZ(node)] + ST[DC(node)];
  }

  bool get(int a, int b){
    unordered_map<int, bool> mp = get(1, 0, N-1, a-1, b-1);

    for (pi par : mp){
      if (par.second) return false;
    }
    return true;
  }

  unordered_map<int, bool> get(int node, int l, int r, int a, int b){
    assert(b >= l && a <= r);

    if (a <= l && r <= b){
      return ST[node];
    }

    unordered_map<int, bool> A, B;
    int m = (l+r) / 2;
    if (a <= m){
      A = get(IZ(node), l, m, a, b);
    }
    if (b >= m+1){
      B = get(DC(node), m+1, r, a, b);
    }

    return A + B;
  }
};

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  segment_tree Seg_Tree(a);

  while(Q--){
    int l, r; cin >> l >> r;
    
    if ((r - l + 1) % 2 != 0){
      cout << "NO\n";
      continue;
    }

    cout << (Seg_Tree.get(l, r) ? "YES\n" : "NO\n");
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
*/