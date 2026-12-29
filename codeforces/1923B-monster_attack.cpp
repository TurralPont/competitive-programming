#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
  int N, K; cin >> N >> K;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<pi> monst(N);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    monst[i] = pi(abs(x), a[i]);
  }

  sort(monst.begin(), monst.end());

  int sum=0;
  for (int i=0; i<N; ++i){
    sum += monst[i].second;

    if ((sum / K + (sum%K != 0)) > monst[i].first){
      cout << "NO\n";
      return;
    }
  }

  cout << "YES\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}