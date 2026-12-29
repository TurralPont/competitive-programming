#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int solve2(vector<int> & a, int K, int N){
  sort(a.rbegin(), a.rend());

  int res=0;
  for (int i=0; i<K-1; ++i){
    res += a[i];
  }

  return res;
}

void solve(){
  int N, K; cin >> N >> K;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;

  for (int i=0; i<N; ++i){
    if (a[i] < b[i]) swap(a[i], b[i]);
  }

  int sum=0;
  for (int n : a) sum += n;

  cout << sum + solve2(b, K, N) + 1 << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}