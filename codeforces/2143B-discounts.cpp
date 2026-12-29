#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K;

  vector<int> a(N), b(K);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;
  sort(a.rbegin(), a.rend());
  sort(b.begin(), b.end());

  int res=0;
  for (int n : a) res+=n;

  int i=0;
  for (int j=0; j<K && i < N; ++j){
    if (b[j] + i > N) break;

    i += b[j];
    res -= a[i-1]; 
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}