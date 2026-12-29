#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int f=0, s=0;
  for (int n : a){
    if (n >= f){
      s = f;
      f = n;
    } else if (n > s){
      s = n;
    }
  }

  for (int n : a) cout << n - (f == n ? s : f) << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}