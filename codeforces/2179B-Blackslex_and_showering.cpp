#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int res=0;
  for (int i=0; i+1<N; ++i){
    res += abs(a[i] - a[i+1]);
  }

  int mx=0;
  for (int i=0; i<N; ++i){
    int act;
    if (i==0){
      act = abs(a[0] - a[1]);
    } else if (i==N-1){
      act = abs(a[N-1] - a[N-2]);
    } else {
      act = abs(a[i] - a[i+1]) + abs(a[i] - a[i-1]) - abs(a[i-1] - a[i+1]);
    }

    mx = max(mx, act);
  }

  cout << res - mx << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}