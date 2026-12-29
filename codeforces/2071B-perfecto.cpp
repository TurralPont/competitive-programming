#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

#define int long long

bool isPerfect(int n){
  int x = sqrt(n);

  return x*x == n;
}

void solve(){
  int N; cin >> N;

  if (isPerfect(N*(N+1)/2)) { // at the end we sum all elements no matter how we arrange them
    cout << "-1\n";
    return;
  }
  
  int sum = 0;
  for (int i=1; i<=N; ++i){
    sum+=i;
    if (isPerfect(sum)){
      cout << i+1 << ' ' << i << ' '; // there is no N that N*(N-1)/2 and N*(N+1)/2 are both perfect squares
      sum+=i+1;
      ++i;
    } else {
      cout << i << ' ';
    }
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