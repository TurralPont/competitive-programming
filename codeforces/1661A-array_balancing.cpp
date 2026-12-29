#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;

  int sum = 0;
  for (int i=0; i+1<N; ++i){
    int x1 = max(a[i], b[i]), x2 = min(a[i], b[i]);
    int y1 = max(a[i+1], b[i+1]), y2 = min(a[i+1], b[i+1]);

    sum += abs(x1 - y1) + abs(x2 - y2);
  }

  cout << sum << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}