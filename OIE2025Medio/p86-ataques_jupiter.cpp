#include <iostream>
#include <vector>
#include <string>
#include <cassert>

using namespace std;

#define int long long

int pot(int a, int b, int MOD){
  if (b == 0) return 1;

  int x = pot(a, b/2, MOD) % MOD;

  if (b % 2 == 0){
    return x * x % MOD;
  } else {
    return x*x % MOD * a % MOD;
  }
}

inline int IZ(int i){ // izquierda (es) = right (en)
  return 2*i; 
}
inline int DC(int i){ // derecha (es) = left (en)
  return 2*i + 1;
}

struct segment_tree{
  int B, P, N;
  vector<int> ST;

  segment_tree(int b, int p, int n) : B(b), P(p), N(n), ST(n * 4, 0) {};

  int get(int a, int b){
    return get(1, 0, N-1, a-1, b-1);
  }

  int get(int node, int l, int r, int a, int b){
    assert(a <= r && b >= l);

    if (a <= l && r <= b){
      return ST[node];
    }

    int m = (l+r) / 2;
    int total = 0;
    int sizR = min(b,r) - m;

    if (a <= m){
      total += get(IZ(node), l, m, a, b) * pot(B, max(sizR, 0LL), P) % P;
    }
    if (sizR > 0){
      total += get(DC(node), m+1, r, a, b) % P;
    }

    return total % P;
  }

  void put(int pos, int val){
    put(1, 0, N-1, pos-1, val);
  }

  void put(int node, int l, int r, int pos, int val){
    assert(l <= pos && pos <= r);

    if (r == l){
      ST[node] = val % P;
      return;
    }

    int m = (l+r) / 2;
    if (pos <= m){
      put(IZ(node), l, m, pos, val);
    } else {
      put(DC(node), m+1, r, pos, val);
    }

    ST[node] = ((ST[IZ(node)] * pot(B, max(r-m, 0LL), P)) % P + ST[DC(node)]) % P;
  }
};

bool solve(){
  int B, P, N; cin >> B >> P >> N;
  if (!cin) return false;

  segment_tree ST(B, P, N);

  string Q; cin >> Q;
  while(Q != "FIN"){
    if (Q == "E"){
      int p, v; cin >> p >> v;
      ST.put(p, v);
    } else if (Q == "H"){
      int a, b; cin >> a >> b;
      cout << ST.get(a, b) << '\n';
    }

    cin >> Q;
  }

  cout << "---\n";
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}