#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int res = 0;
  int prev = 0;
  for (int i=1; i<N; ++i){
    int x0 = a[i-1], y0 = prev; // f * 2^s = a_i
    int x1 = a[i], y1; 

    if (x0 <= x1){
      y1 = y0;
      while (y1 > 0 && x1 >= 2 * x0){
        --y1;
        x1 /= 2;
      }
    } else {
      y1 = y0;
      while(x1 < x0){
        x1 *= 2;
        ++y1;
      }
    }
    prev = y1;

    res += y1;
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}