#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){ // if a = b, then XOR(all) = 0
  int N; cin >> N;

  if (N%2 == 0 && N%4 != 0){
    int x = 0;
    for (int i=1; i<=N-3; ++i) {
      cout << i << ' ';
      x ^= i;
    }
    cout << (1<<29) << ' ' << (1<<30) << ' ' << (((1<<29) ^ (1<<30)) ^ x) << '\n';
    return;
  }  

  vector<int> res(N);
  for (int i=2; i-2<N-N%2; ++i){
    if (i % 2 == 0){
      res[i-2] = i+1;
    } else {
      res[i-2] = i-1;
    }
  }

  if (N % 2 == 1){
    res[N-1] = ((N-1) % 4 != 0);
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