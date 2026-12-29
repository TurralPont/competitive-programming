#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  sort(a.begin(), a.end());

  int ans = 0, curr = 0, j=0;
  for (int i=0; i<N; ++i){
    curr += a[i];

    while(j < N && (curr > M || a[i] - 1 > a[j])){ // sliding window
      curr -= a[j];
      ++j;
    }
    if (j>=N) break;

    ans = max(ans, curr);
  }

  cout << ans << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}