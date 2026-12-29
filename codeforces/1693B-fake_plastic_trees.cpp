#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

int DFS(int i, vector<vector<int> > & G, vector<pi> & ranges, int & res){
  int sum = 0;
  for (int j : G[i]){
    sum += DFS(j, G, ranges, res);
  }

  if (sum >= ranges[i].first){
    return min(sum, ranges[i].second);
  }

  ++res;
  return ranges[i].second;
}

void solve(){
  int N; cin >> N;

  vector<vector<int> > G(N+1);
  for (int i=2; i<=N; ++i){
    int p; cin >> p;
    G[p].push_back(i);
  }

  vector<pi> ranges(N+1);
  for (int i=1; i<=N; ++i){
    cin >> ranges[i].first >> ranges[i].second;
  }

  int res=0;
  DFS(1, G, ranges, res);

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}