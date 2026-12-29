#include <iostream>
#include <vector>

using namespace std;

inline int IZQDA(int node){
  return node * 2;
}
inline int DCHA(int node){
  return node * 2 + 1;
}

struct segment_tree {
  int numElements;
  vector<int> st, pending;

  segment_tree(int N) : numElements(N), st(4*N, 0), pending(4*N, 0) {}

  segment_tree(vector<int> & vec) : numElements(vec.size()), st(vec.size() * 4, 0), pending(vec.size()*4, 0){
    init(vec, 1, 0, numElements-1);
  }

  void init(vector<int> & v, int node, int l, int r){
    if (l == r) {
      st[node] = v[l];
      return;
    }

    int m = (l+r) / 2;
    init(v, IZQDA(node), l, m);
    init(v, DCHA(node), m+1, r);
    st[node] = st[IZQDA(node)] + st[DCHA(node)];
  }

  int query(int a, int b){
    return query(1, 0, numElements-1, a, b);
  }

  int query(int node, int l, int r, int a, int b){
    assert(b >= l || a <= r);

    solvePending(node, l, r);

    if (a <= l && r <= b){
      return st[node];
    }

    int m = (l+r) / 2;
    int dcha=0, izqda=0;
    if (a <= m){
      izqda = query(IZQDA(node), l, m, a, b);
    } 
    if (b > m){
      dcha = query(DCHA(node), m+1, r, a, b);
    }

    return izqda + dcha;
  }

  void updateSingle(int pos, int val){
    updateSingle(1, 0, numElements-1, pos, val);

    /*
    it equals to updateRange(pos, pos, val - query(pos, pos)); too many pos :(
    This in O(log N) with 2 * log N ops
    But it just saves implementation time, its slower in reality
    */
  }

  void updateSingle(int node, int l, int r, int pos, int val){ // I could've made it so pending has two states, to change or to sum but I'm just o lazy (you get it?)
    assert((l <= pos) && (pos <= r)); 

    solvePending(node, l, r);

    if (l==r) {
      st[node] = val;
      return;
    }

    int m = (l+r) / 2;
    if (pos <= m){
      updateSingle(IZQDA(node), l, m, pos, val);
    } else {
      updateSingle(DCHA(node), m+1, r, pos, val);
    }

    st[node] = st[DCHA(node)] + st[IZQDA(node)];
  }

  void updateRange(int a, int b, int val){
    updateRange(1, 0, numElements-1, a, b, val);
  }

  void updateRange(int node, int l, int r, int a, int b, int val){
    solvePending(node, l, r);

    if (b < l || r < a) return;

    if (a <= r && l <= b){
      addPending(node, val);
      solvePending(node, l, r);

      return;
    }

    int m = (l+r) / 2;
    updateRange(IZQDA(node), l, m, a, b, val);
    updateRange(DCHA(node), m+1, r, a, b, val);

    st[node] = st[DCHA(node)] + st[IZQDA(node)];
  }

  void solvePending(int node, int l, int r){
    if (pending[node] == 0) return;

    st[node] += (r - l + 1) * pending[node];

    if (l != r){
      addPending(IZQDA(node), pending[node]);
      addPending(DCHA(node), pending[node]);
    }
    
    pending[node] = 0;
  }

  void addPending(int node, int val){
    pending[node] += val;
  }
};

int main(){
  cout << "Size: ";
  int N; cin >> N;

  cout << "Write " << N << " nums: ";
  vector<int> v(N);
  for (int & x : v) cin >> x;

  segment_tree ST(v);

  cout << "H for help\n";

  char Q; cin >> Q;
  while(Q != 'S'){
    if (Q == 'H'){
      cout << "S to stop\nU to sum val to a range a to b\nQ to find the sum from a to b\nu to change a pos to val\nW to show the list\n";
    } else if (Q == 'U'){
      int a, b, v;
      cout << "Val: "; cin >> v;
      cout << "A: "; cin >> a;
      cout << "B: "; cin >> b;

      ST.updateRange(a,b,v);
    } else if (Q == 'u'){
      int p, v;
      cout << "Val: "; cin >> v;
      cout << "Pos: "; cin >> p;

      ST.updateSingle(p, v);
    } else if (Q == 'Q'){
      int a, b; 
      cout << "A: "; cin >> a;
      cout << "B: "; cin >> b;

      cout << ST.query(a, b) << '\n';
    } else if (Q == 'W'){
      for (int i=0; i<N; ++i){
        cout << ST.query(i,i) << ' ';
      }
      cout << '\n';
    } else{
      cout << "idk\n";
    }

    cin >> Q;
  }

  return 0;
}