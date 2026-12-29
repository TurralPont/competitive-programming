#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> h(N);
  for (int & x : h) cin >> x;

  int ans = 0;
  int j=N-1;
  for (int i=0; i<N && h[i] > i; ++i){
    while(h[j] < i+1) --j;
  
    ans += abs(h[i] - (j + 1)); 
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