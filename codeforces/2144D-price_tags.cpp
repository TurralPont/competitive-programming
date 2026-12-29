#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
  int N, Y; cin >> N >> Y;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int mx=a.front();
  for (int i=0; i<N; ++i) mx = max(mx, a[i]);

  if (mx == 1){
    cout << N << '\n';
    return;
  }

  vector<int> cnt(mx+1, 0);
  for (int n : a) cnt[n]++;

  vector<int> RSQ(mx+1); RSQ[0] = cnt[0];
  for (int i=1; i<=mx; ++i) {
    RSQ[i] = RSQ[i-1] + cnt[i];
  }


  int res = -INF;
  for (int x=2; x<=mx; ++x){
    int total=0;
    for (int p=1; (p - 1) * x < mx; ++p){
      int tags = RSQ[min(mx, p*x)] - RSQ[p*x - x];
      total += tags*p - (max(0LL, tags - cnt[p]))*Y;
    }
    res = max(res, total);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}