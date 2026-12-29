//#include "train.h"
#include <iostream>
#include <vector>

using namespace std;


vector<int> who_wins(vector<int> a, vector<int> r, vector<int> u, vector<int> v){
  int N = a.size(), M = u.size(); // 1 -> the battery person has it

  vector<vector<int> > G(N), F(N);
  for (int i=0; i<M; ++i){
    G[u[i]].push_back(v[i]);
    F[v[i]].push_back(u[i]);
  }
  
  vector<int> w(N);
  // too much 4 me

  return w;
}

/*
int main(){
  int N, M; cin >> N >> M;

  vector<int> a(N), r(N), u(M), v(M);

  for (int & x : a) cin >> x;
  for (int & x : r) cin >> x;

  for (int i=0; i<M; ++i){
    cin >> u[i] >> v[i];
  }

  vector<int> w = who_wins(a,r,u,v);

  for (int n : w) cout << n << ' ';
  cout << '\n';
}
*/