#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> res(2*N, 1);
  res[0] = res[N] = N;
  for (int i=N-1, j=1; i>=1; --i,++j){
    res[j] = res[j + 2*i] = i;
  }

  for (int n : res) cout << n << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}