#include <iostream>
#include <vector>

using namespace std;

#define int long long

int gcd(int a, int b){
  if (b == 0) return a;

  return gcd(b, a%b);
}

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> a(N);
  for (int & x : a) cin >> x;
  
  for (int i=0; i<Q; ++i){
    int K; cin >> K;
    int total=0;
    for (int i=0; i<N; ++i){
      if (gcd(K, i+1) == 1) total += a[i];
    }

    cout << total << ' ';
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