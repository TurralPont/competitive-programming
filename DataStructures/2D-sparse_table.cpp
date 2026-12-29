#include <iostream>
#include <vector>

using namespace std;

#define vi vector<int>
#define vii vector<vi>
#define viii vector<vii>
#define viiii vector<viii>

int log2(int n){
  return 31 - __builtin_clz(n);
}

struct sparse_table { 
  viiii st;
  vii a;
  int N, M;

  sparse_table (vii vec, int _N, int _M) : a(vec), N(_N), M(_M) { // O(N·M·logN·logM)
    int lgN = log2(N), lgM = log2(M);

    st.assign(N, viii(lgN+1, vii(M, vi(lgM+1))));
    
    for (int ir=0; ir<N; ++ir){
      for (int ic = 0; ic<M; ++ic) st[ir][0][ic][0] = a[ir][ic];

      for (int kc = 1; kc <= lgM; ++kc){
        for (int ic=0; ic + (1<<(kc-1))<M; ++ic) st[ir][0][ic][kc] = min(st[ir][0][ic][kc-1], st[ir][0][ic + (1<<(kc-1))][kc-1]);
      }
    }

    for (int kr = 1; kr<=lgN; ++kr){
      for (int ir=0; ir + (1<<(kr-1))<N; ++ir){
        for (int ic = 0; ic<M; ++ic){
          for (int kc=1; kc<=lgM; ++kc){
            st[ir][kr][ic][kc] = min(st[ir][kr-1][ic][kc], st[ir + (1<<(kr-1))][kr-1][ic][kc]);
          }
        }
      }
    } 
  }

  int get(int x1, int y1, int x2, int y2){ // O(1)
    int dx = x2-x1+1, dy = y2-y1+1;
    int lgX = log2(dx), lgY = log2(dy);

    int op1 = min(st[x1][lgX][y1][lgY], st[x1][lgX][y2 - (1 << lgY) + 1][lgY]); // four cuadrants
    int op2 = min(st[x2 - (1 << lgX) + 1][lgX][y1][lgY], st[x2 - (1 << lgX) + 1][lgX][y2 - (1 << lgY) + 1][lgY]);
    return min(op1, op2);
  }
};

int main(){
  int N, M; cin >> N >> M;
  vii a(N, vi(M));
  for (vi & v : a) 
    for (int & x : v) cin >> x;;

  sparse_table RMQ(a, N, M);

  int Q; cin >> Q;
  while(Q--){
    int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;

    cout << RMQ.get(x1, y1, x2, y2) << '\n';
  }
}