#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
  int N, M; cin >> N >> M;

  vector<vector<int> > G(N+1);
  for (int i=0; i<M; ++i){
    int u, v; cin >> u >> v;

    G[u].push_back(v);
    G[v].push_back(u);
  }

  vector<pi> desired(N);
  for (int i=1; i<=N; ++i){
    int x; cin >> x;
    desired[i-1] = pi(x,i);
  }
  sort(desired.begin(), desired.end());

  vector<int> MEX(N+1, 1);
  for (int i=0; i<N; ++i){
    int u = desired[i].second, val = desired[i].first;

    if (val != MEX[u]){
        cout << "-1\n";
        return;
    }

    for (int v : G[u]){
        if (MEX[v] == val){
            MEX[v]++;
        }
    }
  }

  for (int i=0; i<N; ++i){
    cout << desired[i].second << ' ';
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}