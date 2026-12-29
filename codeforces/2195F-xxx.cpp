#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

struct func {
  int a, b, c;

  func(int _a, int _b, int _c) : a(_a), b(_b), c(_c) {};

  int getVal(int x){
    return a*x*x + b*x + c;
  }
};

bool indep(func A, func B){
  int da = A.a-B.a, db = A.b - B.b, dc = A.c - B.c;

  if (da != 0){
    int D = db*db - 4*da*dc;
    return D < 0;
  } else if (db != 0){
    return false;
  } else {
    return dc != 0;
  }
}

bool operator>(func a, func b){
  return a.getVal(0) > b.getVal(0);
}

void solve(){
  int N; cin >> N;

  vector<func> F;
  for (int i=0; i<N; ++i){
    int a, b, c; cin >> a >> b >> c;

    func f(a,b,c);
    F.push_back(f);
  }

  vector<vector<int> > DAG(N);
  vector<int> inDegree(N,0);
  for (int i=0; i<N; ++i){
    for (int j=0; j<N; ++j){
      if (i==j) continue;

      if (indep(F[i], F[j]) && F[i] > F[j]){
        DAG[i].push_back(j);
        inDegree[j]++;
      }
    }
  }

  queue<int> q;
  for (int i = 0; i < N; ++i){
    if (inDegree[i] == 0) q.push(i);
  }

  vector<int> topo;
  while (!q.empty()){
    int u = q.front(); 
    q.pop();
    topo.push_back(u);

    for (int v : DAG[u]){
      inDegree[v]--;
      if (inDegree[v] == 0) q.push(v);
    }
  }

  vector<int> distIn(N, 0);
  for (int u : topo){
    for (int v : DAG[u]){
      distIn[v] = max(distIn[v], distIn[u] + 1);
    }
  }

  vector<int> distOut(N, 0);
  for (int i = N - 1; i >= 0; --i){
    int u = topo[i];
    for (int v : DAG[u]){
      distOut[u] = max(distOut[u], distOut[v] + 1);
    }
  }

  for (int i=0; i<N; ++i){
    cout << distIn[i] + distOut[i] + 1 << ' ';
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}