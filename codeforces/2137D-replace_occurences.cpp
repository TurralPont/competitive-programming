#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> b(N);
  for (int & x : b) cin >> x;

  vector<vector<int> > apps(N+1);
  vector<int> a(N);

  int actual = 1;
  for (int i=0; i<N; ++i){
    apps[b[i]].push_back(i);

    if (apps[b[i]].size() % b[i] == 0){
      for (int j : apps[b[i]]){
        a[j] = actual;
      }
      ++actual;
      apps[b[i]].clear();
    }
  }
  
  for (int i=1; i<=N; ++i){
    if (!apps[i].empty()){
      cout << "-1\n";
      return;
    }
  }

  for (int n : a) cout << n << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}