#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;
  sort(a.begin(), a.end());

  if (N < 3){
    cout << "-1\n";
    return;
  }

  int sum=0;
  for (int n : a) sum += n;

  int m = a[N/2];
  // (S+x)/2n > m ==> 2·m·n - S < x -> x = 2·m·n - S + 1
  int x = 2*N*m - sum + 1;
  cout << max(0LL, x) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}