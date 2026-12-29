#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
  int N; cin >> N;

  vector<pi> a(N);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    a[i] = pi(x, i);
  }
  sort(a.begin(), a.end());

  vector<int> res(N);

  int l=0, r=N-1, ix=N;
  while(l <= r){
    bool neg = (a[l].first == N-1 - r);
    bool pos = (a[r].first == N - l);

    if (neg == pos){
      cout << "NO\n";
      return;
    }

    if (neg){
      res[a[l].second] = -ix;
      ++l;
    } else {
      res[a[r].second] = ix;
      --r;
    }

    --ix;
  }

  cout << "YES\n";
  for (int n : res) cout << n << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}