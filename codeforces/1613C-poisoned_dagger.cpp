#include <iostream>
#include <vector>

using namespace std;

#define int long long

bool canDefeat(int k, int N, int H, vector<int> & a){
  for (int i=0; i+1<N; ++i){
    H -= min(k, a[i+1]-a[i]);
  }
  H -= k;

  return H <= 0;
}

void solve(){
  int N, H; cin >> N >> H;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  
  int l=0, r=H, mid;
  while(l+1 < r){
    mid = (l+r)/2;

    if (canDefeat(mid, N, H, a)){
      r = mid;
    } else {
      l = mid;
    }
  }
  cout << r << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}