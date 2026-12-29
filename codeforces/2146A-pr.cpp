#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> apps;
  int actual=1;
  int prev; cin >> prev;
  for (int i=1; i<N; ++i){
    int x; cin >> x;

    if (x==prev){
      ++actual;
    } else {
      apps.push_back(actual);
      actual = 1;
    }
    prev = x;
  }
  apps.push_back(actual);

  sort(apps.begin(), apps.end());

  N = apps.size();
  int mx=0;
  for (int i=0; i<N; ++i){
    mx = max(mx, apps[i]*(N-i));
  }

  cout << mx << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}