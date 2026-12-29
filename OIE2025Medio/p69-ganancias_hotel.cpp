#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int MOD = 78787;

bool solve(){
  int K, N; cin >> K >> N;
  if (!cin) return false;

  vector<int> dias(N);
  for (int & x : dias) cin >> x;

  int price = K, ans=0;
  for (int i=0; i<N/2; ++i){
    ans += ((dias[i]+dias[N-i-1])*price) % MOD;

    price = (price * 3) % MOD;
  }

  if (N%2==1){
    ans += price * dias[N/2];
  }
  
  cout << ans % MOD << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}