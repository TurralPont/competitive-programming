#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K;
  K = K % (N+1);

  vector<int> a(N);
  for (int & x : a) cin >> x;

  if (K == 0){
    for (int n : a) cout << n << ' ';
    cout << '\n';
    return;
  }

  int sum=0;
  for (int n : a) sum+=n;
  int miss = N*(N+1)/2 - sum;
  a.push_back(miss);

  ++N;
  for (int i=N-K; i<N-K+(N-1); ++i){
    cout << a[i % N] << ' ';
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