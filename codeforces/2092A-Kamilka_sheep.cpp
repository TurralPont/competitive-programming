#include <iostream>

using namespace std;

void solve(){
  int N; cin >> N;
  int mx=0, mn=1e9+1;
  
  for (int i=0; i<N; ++i){
    int n; cin >> n;
    mx = max(mx, n);
    mn = min(mn, n);
  }

  cout << mx - mn << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}