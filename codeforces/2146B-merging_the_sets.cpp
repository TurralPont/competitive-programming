#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;

  vector<int> apps(M+1, 0);
  apps[0]=1;
  vector<vector<int> > sets(N);
  for (int i=0; i<N; ++i){
    int l; cin >> l;
    sets[i] = vector<int>(l);
    for (int j=0; j<l; ++j){
      int s; cin >> s;

      apps[s]++;
      sets[i][j] = s;
    }
  }

  for (int n : apps){
    if (n == 0){
      cout << "NO\n";
      return;
    }
  }

  int t=0;
  for (int i=0; i<N && t < 2; ++i){
    bool okay=true;

    for (int j=0; okay && j< (int)sets[i].size(); ++j){
      okay &= apps[sets[i][j]] > 1;
    }
    if (okay) ++t;
  }

  cout << (t >= 2 ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}