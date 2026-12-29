#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N); 
  for (int & x : a) cin >> x;

  vector<int> RSQ(N);
  RSQ[N-1] = a[N-1];
  for (int i=N-2; i>=0; --i) RSQ[i] = RSQ[i+1] + a[i];

  int res = RSQ[0];
  for (int i=1; i<N; ++i) if (RSQ[i] > 0) res += RSQ[i];

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}