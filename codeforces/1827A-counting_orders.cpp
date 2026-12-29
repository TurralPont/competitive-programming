#include <iostream>
#include <vector>
#include <algorithm>

using namespace std; 

#define int long long

const int MOD = 1e9+7;

void solve(){
  int N; cin >> N;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;
  sort(a.begin(), a.end());
  sort(b.rbegin(), b.rend());

  int res = 1;
  for (int i=0; i<N; ++i){
    int pos = upper_bound(a.begin(), a.end(), b[i]) - a.begin();
    
    res = (res * max(N - pos - i, 0LL)) % MOD;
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