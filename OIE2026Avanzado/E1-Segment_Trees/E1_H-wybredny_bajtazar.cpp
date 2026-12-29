#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct lazyLights {
  int to[5];

  lazyLights() {
    clear();
  }

  void addChange(int a, int b){
    if (a == b) return;
    for (int i = 0; i < 5; ++i){
      if (to[i] == a){
        to[i] = b;
      }
    }
  }

  void addLazy(lazyLights & a){
    int newto[5];
    for (int i = 0; i < 5; ++i){
      newto[i] = a.to[to[i]];
    }
    for (int i = 0; i < 5; ++i) to[i] = newto[i];
  }

  void clear(){
    for (int i = 0; i < 5; ++i) to[i] = i;
  }
};

struct lights {
  int app[5];

  lights() {
    for (int i=0; i<5; ++i) app[i] = 0;
  }

  void add(int a){
    app[a]++;
  }

  void updateLazy(lazyLights & change){
    int newapp[5] = {0,0,0,0,0};
    for (int i = 0; i < 5; ++i){
      int j = change.to[i];
      newapp[j] += app[i];
    }
    for (int i = 0; i < 5; ++i) app[i] = newapp[i];
  }

  char getUnique(){
    for (int i=0; i<5; ++i){
      if (app[i] > 0){
        return (i+'a');
      }
    }

    return 'x';
  }
};

lights operator+(lights a, lights b){
  lights res;

  for (int i=0; i<5; ++i){
    res.app[i] = a.app[i] + b.app[i];
  }
  return res;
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
  vector<lights> st;
  vector<lazyLights> lazy;

  segment_tree(string a) : numElements(a.size()) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, lights());
    lazy.assign(2*N, lazyLights());

    for (int i=0; i<numElements; ++i) st[i+N].add(a[i]-'a');
    for (int i=N-1; i>=1; --i) st[i] = st[L(i)] + st[R(i)];
  }

  void addPending(int node, lazyLights lz){
    lazy[node].addLazy(lz);
  }

  void addPending(int node, int a, int b){
    lazy[node].addChange(a, b);
  }

  void push_down(int node){
    if (node < N){
      addPending(L(node), lazy[node]);
      addPending(R(node), lazy[node]);
    }

    st[node].updateLazy(lazy[node]);
    lazy[node].clear();
  }

  void update(int node, int l, int r, int & p, int a, int b){
    push_down(node);

    if (p <= 0) return;

    int apps = st[node].app[a];

    if (apps == 0) return;

    if (apps <= p){
      p -= apps;

      addPending(node, a, b);
      push_down(node);
      return;
    } 

    int m = (l+r)/2;
    update(L(node), l, m, p, a, b);
    update(R(node), m+1, r, p, a, b);

    st[node] = st[L(node)] + st[R(node)];
  }

  void update(int p, int a, int b){
    update(1, 0, N-1, p, a-'a', b-'a');
  }

  string getLights(){
    for (int i=1; i<2*N; ++i) push_down(i);

    string res(numElements, '-');
    for (int i=0; i<numElements; ++i) res[i] = st[i+N].getUnique();

    return res;
  }
};

void solve(){
  int N, Q; cin >> N >> Q;

  string s; cin >> s;

  segment_tree Seg(s);
  while(Q--){
    int p; cin >> p;
    char a, b; cin >> a >> b;

    Seg.update(p, a, b);
  }

  cout << Seg.getLights() << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}