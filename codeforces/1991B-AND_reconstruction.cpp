#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N), b(N-1);
  for (int & x : b) cin >> x;

  a[0] = b[0];
  a[N-1] = b[N-2];

  for (int i=1; i<N-1; ++i){
    a[i] = b[i-1] | b[i];

    if ((a[i-1] & a[i]) != b[i-1]){
      cout << "-1\n";
      return;
    }
  }

  for (int n : a) cout << n << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}