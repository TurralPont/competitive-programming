#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int ix=0; 
  while (ix < N && a[ix] == N-ix) ++ix;

  for (int i=0; i<ix; ++i){
    cout << a[i] << ' ';
  }
  for (int i=N-1; i>=ix; --i){
    cout << a[i] << ' ';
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