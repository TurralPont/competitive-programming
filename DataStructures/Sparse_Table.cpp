#include <iostream>
#include <vector>

using namespace std;

int log2(int n){
  return 31 - __builtin_clz(n);
}

struct sparse_table {
  vector<vector<int> > st;
  vector<int> a;
  int N;

  sparse_table (vector<int> vec) : a(vec), N(a.size()) {
    int lg = log2(N);

    st.assign(N, vector<int>(lg+1));
    for (int i=0; i<N; ++i) st[i][0] = a[i];

    for (int k=1; k<=lg; ++k){
      for (int i=0; i<N && i + (1<<(k-1)) < N; ++i){
        st[i][k] = min(st[i][k-1], st[i+(1 << (k-1))][k-1]);
      }
    }
  }

  int get(int a, int b){
    int l = log2(b - a + 1);

    return min(st[a][l], st[b-(1 << l)+1][l]);
  }
};

int main(){
  int N; cin >> N;
  vector<int> a(N);
  for (int & x : a) cin >> x;

  sparse_table RMQ(a);

  int Q; cin >> Q;
  while(Q--){
    int l, r; cin >> l >> r;

    cout << RMQ.get(l,r) << '\n';
  }
}