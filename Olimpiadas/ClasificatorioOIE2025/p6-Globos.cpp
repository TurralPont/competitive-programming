#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;
  vector<int> globos(N);
  for (int & x : globos) cin >> x;

  for (int i=1; i<=M; ++i){
    int prev = 0; int mx = 1, actual = 0;
    for (int n : globos){
      if (n == i) continue;

      if (n==prev) actual++;
      else {
        mx = max(actual, mx);
        actual=1;
      }
      prev = n;
    }
    mx = max(actual, mx);
    cout << mx << ' ';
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