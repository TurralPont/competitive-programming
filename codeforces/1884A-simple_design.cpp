#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int sum(int n){
  int ans=0;
  while(n>0){
    ans += n%10;
    n/=10;
  }
  return ans;
}

void solve(){
  int X, K; cin >> X >> K;

  int res = X;
  while(sum(res) % K != 0) ++res;

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}