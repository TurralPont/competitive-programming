#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K;

  vector<int> h(N);
  for (int & x : h) cin >> x;

  while (--K){
    int j=0;
    while(j<N-1 && h[j] >= h[j+1]) j++;
    if (j == N-1) break;
    
    h[j]++;
  }

  int j=0;
  while(j<N-1 && h[j] >= h[j+1]) j++;
    
  cout << (j == N-1 ? -1 : j+1) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}