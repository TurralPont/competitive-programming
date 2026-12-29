#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int mn1=1e9+2, mn2=1e9+1;
  for (int i=0; i<N; ++i){
    int x = a[i];
    if (x <= mn1){
      mn2 = mn1;
      mn1 = x;
    } else if (x < mn2){
      mn2 = x;
    }
  }

  cout << max(mn1, mn2-mn1) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}