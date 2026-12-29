#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;
  vector<int> b(N);
  for (int & x : b) cin >> x;

  for (int i=0; i<N; ++i){
    a[i] = max(a[i], b[i]);
  }
  for (int i=N-2; i>=0; --i){
    a[i] = max(a[i], a[i+1]);
  }

  vector<int> prefixSum(N+1, 0);
  for (int i=1; i<=N; ++i){
    prefixSum[i] = prefixSum[i-1] + a[i-1];
  }

  while (Q--){
    int l, r; cin >> l >> r;

    cout << prefixSum[r] - prefixSum[l-1] << ' ';
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}