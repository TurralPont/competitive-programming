#include <iostream>
#include <vector>

using namespace std;

#define vi vector<int>
#define vii vector<vi>
#define viii vector<vii>

int log2(int n){
  return 31 - __builtin_clz(n);
}

struct sparse_table { 
  viii st;
  vii a;
  int N, M;

  sparse_table (int _N, int _M) : N(_N), M(_M) { // O(N·M·logN·logM)
    int lg = log2(min(N,M));

    a.assign(N, vi(M));
    for (int i=0; i<N; ++i){
      for (int j=0; j<M; ++j){
        cin >> a[i][j];
      }
    }

    st.assign(N, vii(vii(M, vi(lg+1))));
    
    for (int i=0; i<N; ++i){
      for (int j=0; j<M; ++j){
        st[i][j][0] = a[i][j];
      }
    }

    for (int k = 1; k<=lg; ++k){
      for (int i=0; i+(1<<(k-1))<N; ++i){
        for (int j=0; j+(1<<(k-1))<M; ++j){
          int op1 = min(st[i][j][k-1], st[i][j + (1 << (k-1))][k-1]); // four cuadrants
          int op2 = min(st[i + (1 << (k-1))][j][k-1], st[i + (1 << (k-1))][j + (1 << (k-1))][k-1]);
          st[i][j][k] = min(op1, op2);
        }
      }
    }
  }

  int get(int x1, int y1, int l){ // O(1)
    int x2 = x1+l-1, y2 = y1+l-1;
    int lg = log2(l);

    int op1 = min(st[x1][y1][lg], st[x1][y2 - (1 << lg) + 1][lg]); // four cuadrants
    int op2 = min(st[x2 - (1 << lg) + 1][y1][lg], st[x2 - (1 << lg) + 1][y2 - (1 << lg) + 1][lg]);
    return min(op1, op2);
  }
};

bool valid(int & k, int & N, int &  M, sparse_table & RMQ){
  for (int i=0; i+k-1<N; ++i){
    for (int j=0; j+k-1<M; ++j){
      if (RMQ.get(i, j, k) >= k){
        return true;
      }
    }
  }

  return false;
}

void solve(){
  int N, M; cin >> N >> M;

  sparse_table RMQ(N, M);

  int l=1, r=min(N, M)+1, mid;
  while(l+1 < r){
    mid = (l+r)/2;

    if (valid(mid, N, M, RMQ)){
      l = mid;
    } else {
      r = mid;
    }
  }

  cout << l << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}