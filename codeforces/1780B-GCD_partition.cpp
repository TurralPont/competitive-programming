#include <iostream>
#include <vector>

using namespace std;

#define int long long

int gcd(int a, int b){
  if (b==0) return a;

  return gcd(b, a%b);
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<int> pref(N+1); pref[0] = 0;
  for (int i=1; i<=N; ++i){
    pref[i] = pref[i-1] + a[i-1];
  }

  int mx=0;
  for (int i=1; i<N; ++i){
    mx = max(mx, gcd(pref[N] - pref[i], pref[i]));
  }

  cout << mx << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}