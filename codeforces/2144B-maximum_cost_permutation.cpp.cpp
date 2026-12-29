#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int zeros=0, sum=0, pos;
  for (int i=0; i<N; ++i){
    int n = a[i];
    sum+=n;
    
    if (n==0){
      zeros++;
      pos = i;
    }
  }

  if (zeros == 1){
    a[pos] = N*(N+1)/2 - sum;
  }

  int l = 0, r=N-1;
  while(l < N && a[l] == l+1) ++l;
  while(r >= 0 && a[r] == r+1) --r;

  cout << max(0LL, r-l + (r!=l)) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}