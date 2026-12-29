#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int ROOT = 0;
const int INF = 2e9+1;

bool DFS(int i, int K, vector<int> & v, vector<vector<int> > & G){
  if (G[i].empty()){
    return K <= v[i];
  }

  int nK = K + max(0LL, K - v[i]);
  if (nK > INF) return false;

  bool res=true;
  for (int j : G[i]){
    res &= DFS(j, nK, v, G);
  }

  return res;
}

bool DFS_root(int K, vector<int> & v, vector<vector<int> > & G){
  if (G[ROOT].empty()){
    return K <= v[ROOT];
  }

  int nK = max(0LL, K - v[ROOT]);

  bool res=true;
  for (int j : G[ROOT]){
    res &= DFS(j, nK, v, G);
  }

  return res;
}

void solve(){
  int N; cin >> N;

  vector<int> v(N);
  for (int & x : v) cin >> x;

  vector<vector<int> > G(N);
  for (int i=1; i<N; ++i){
    int p; cin >> p;
    G[p-1].push_back(i);
  }

  int l=0, r=INF+1, mid;
  while(l+1 < r){
    mid = (l+r)/2;

    if (DFS_root(mid, v, G)){
      l = mid;
    } else {
      r = mid;
    }
  }

  cout << l << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}