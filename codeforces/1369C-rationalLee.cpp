#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

bool comp(int a, int b){
  return (a >= b && b!=1) || a == 1;
}

void solve(){
  int N, K; cin >> N >> K;

  vector<int> a(N), b(K);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;
  sort(a.begin(), a.end());
  sort(b.begin(), b.end());

  int sum = 0;
  int l=0, r=N-1;
  for (int i=0; i<K && b[i]==1; ++i){
    sum += a[r]*2;
    --r;
  }

  for (int i=K-1; i>=0; --i){
    if (b[i] == 1) {
      break;
    }
    sum += a[l] + a[r];
    --r;
    l+=b[i]-1;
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