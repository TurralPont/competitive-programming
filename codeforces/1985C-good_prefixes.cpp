#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  int sum = 0, mx = 0;
  int res = 0;
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    sum += x; mx = max(mx, x);
    
    if (mx*2 == sum) res++;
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