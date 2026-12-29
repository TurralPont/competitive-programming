#include <iostream>
#include <vector>
#include <string>
#include <cassert>

using namespace std;

int getSign(int n){
  return (n == 0 ? 0 : (n < 0 ? -1 : 1));
}

char getChar(int n){
  switch (n)
  {
  case 0:
    return '0';
  case -1:
    return '-';
  case 1:
    return '+';
  default:
    return 'x';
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
  vector<int> ST;

  segment_tree(vector<int> & vec) : N(vec.size()), ST(4*vec.size()) {
    init(1, 0, N-1, vec);
  }

  void init(int node, int l, int r, vector<int> & v){
    if (l == r){
      ST[node] = getSign(v[l]);
      return;
    }

    int m = (l+r) / 2;

    init(IZ(node), l, m, v);
    init(DC(node), m+1, r, v);

    ST[node] = ST[IZ(node)] * ST[DC(node)];
  }

  int get(int a, int b){
    return get(1, 0, N-1, a-1, b-1);
  }

  int get(int node, int l, int r, int a, int b){
    assert(b >= l && a <= r);

    if (a <= l && r <= b){
      return ST[node];
    }

    int product = 1;
    int m = (l+r) / 2;
    if (a <= m){
      product *= get(IZ(node), l, m, a, b);
    }
    if (b >= m+1){
      product *= get(DC(node), m+1, r, a, b);
    }

    return product;
  }

  void put(int pos, int val){
    put(1, 0, N-1, pos-1, getSign(val));
  }

  void put(int node, int l, int r, int pos, int val){
    assert(l <= pos && pos <= r);

    if (l == r){
      ST[node] = val;
      return;
    }

    int m = (l+r) / 2;
    if (pos <= m){
      put(IZ(node), l, m, pos, val);
    } else {
      put(DC(node), m+1, r, pos, val);
    }

    ST[node] = ST[IZ(node)] * ST[DC(node)];
  }
};

bool solve(){
  int N, Q; cin >> N >> Q;
  if (N==0 && Q==0) return false;

  vector<int> nums(N);
  for (int & x : nums) cin >> x;

  segment_tree ST(nums);

  while(Q--){
    char req; cin >> req;

    if (req == '?'){
      int a, b; cin >> a >> b;
      cout << getChar(ST.get(a, b));
    } else if (req == 'C'){
      int p, v; cin >> p >> v;
      ST.put(p, v);
    }
  }

  cout << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}