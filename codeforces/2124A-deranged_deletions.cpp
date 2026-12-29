#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  for (int i=1; i<N; ++i){
    if (a[i-1] > a[i]){
      cout << "YES\n";
      cout << "2\n" << a[i-1] << ' ' << a[i] << '\n';
      return;
    }
  }

  cout << "NO\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}