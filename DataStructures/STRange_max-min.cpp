// i'll code it later
// vector<pi> -> {max, min}
// pending -> the same
// update -> sum values || change values (i'll do both) -> 2 pendinggs ({int, bool}, to see if it sums or it changes directly)
/*
Hay un campo de trigo con diferentes bichos de diferente nivel, 
los insecticidas tienen cada uno un rango, i.e., si hay bichos de nivel 1
al lado de nivel 10, se necesita un insecticida de nivel 10 para alcanzar los diferentez bichos. (max) - (min) + 1.
Se va apuntando cuando los bichos de una zona suben de nivel desde la parcela a hasta b,
y cuando unas parcelas contiguas les llueve, desde a hasta b, hay que usar insecticida de nuevo.
El granjero no le importa los costes, solo quiere, para cada vez que llueva, usar un unico insecticida
para esa zona del menor nivel para evitar que la cosecha se empeore

Se empieza con un cultivo de N parcelas lineal, en el que cada parcela tiene bichos de nivel a_i
Se escribe Q, las consultas, con un S para subir de nivel seguido de a y b, el rango y v, los niveles que suben.
o una P para consultar el pesticida necesario entre a y b.

solvePending-> max + val, min + val 

neutro -> {-INF, INF}
*/
#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

#define pi pair<int,int>

const int INF = 1e9;

pi combine(pi a, pi b){
  int f = max(a.first, b.first), s = min(a.second, b.second);

  return pi(f, s);
}

pi sumVal(pi a, int v){
  return pi(a.first + v, a.second + v);
}

inline int IZ(int node){
    return node * 2;
}
inline int DC(int node){
    return node * 2 + 1;
}

struct segment_tree{
  int numElements;
  vector<pi> st; // {max, min}
  vector<int> pending;
  
  segment_tree(int N) : numElements(N), st(N*4, pi(0,0)), pending(N*4, 0) {}
  
  int query(int a, int b){
    pi res = query(1, 0, numElements-1, a, b);
    return res.first - res.second;
  }
  
  pi query(int node, int l, int r, int a, int b){
    assert(b >= l && a <= r);

    solvePending(node, l, r);
    
    if (a <= l && r <= b){
      return st[node];
    }
    
    int m = (l+r) / 2;
    pi izq = pi(-INF,INF), dcha = pi(-INF,INF);
    
    if (a <= m){
      izq = query(IZ(node), l, m, a, b);
    }
    if (b >= m+1){
      dcha = query(DC(node), m+1, r, a, b);
    }
    
    return combine(izq, dcha);
  }
  
  void updateRange(int a, int b, int val){
    updateRange(1, 0, numElements-1, a, b, val);
  }

  void updateRange(int node, int l, int r, int a, int b, int val){
    solvePending(node, l, r);
    
    if (b < l || a > r) return;

    if (a <= l && r <= b){
      addPending(node, val);
      solvePending(node, l, r);
      return;
    }

    int m = (l+r) / 2;
    if (a <= m){
      updateRange(IZ(node), l, m, a, b, val);
    } 
    if (b >= m+1){
      updateRange(DC(node), m+1, r, a, b, val);
    }

    st[node] = combine(st[DC(node)], st[IZ(node)]);
  }

  void solvePending(int node, int l, int r){
    if (pending[node] == 0) return;

    st[node] = sumVal(st[node], pending[node]);

    if (l!=r){
      addPending(IZ(node), pending[node]);
      addPending(DC(node), pending[node]);
    }
    
    pending[node] = 0;
  }

  void addPending(int node, int val){
    pending[node] += val;
  }
};

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int N; cin >> N;
  segment_tree Parcelas(N);

  int Q; cin >> Q;
  while(Q--){
    char q; cin >> q;
    if (q == 'U'){
      int a, b, val; cin >> a >> b >> val;
      --a; --b;
      Parcelas.updateRange(a,b,val);
    } else if (q == 'Q'){
      int a, b; cin >> a >> b;
      --a; --b;
      cout << Parcelas.query(a,b) << '\n';
    } 
  }
  return 0;
}