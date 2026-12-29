#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

bool solve(){
  int N; cin >> N;
  if (N == 0) return false;

  vector<int> coins(N);
  for (int & x : coins) cin >> x;

  if (N <= 2){
    cout << N << '\n';
    return true;
  }

  int res = 0, sum = 0;
  for (int i=0; i+1<N; ++i){
    if (coins[i] + sum < coins[i+1]) {
      ++res;
      sum += coins[i];
    }
  }
  ++res;

  cout << res << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}