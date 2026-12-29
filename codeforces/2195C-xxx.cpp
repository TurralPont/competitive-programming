#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int res = 0;
  for (int i=0; i+1<N; ++i){
    if (a[i] == a[i+1] || a[i] == 7 - a[i+1]){
      ++res;
      ++i;
    }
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