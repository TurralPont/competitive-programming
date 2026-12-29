#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, L, R; cin >> N >> L >> R;
  --L; --R;

  vector<int> left(R+1), right(N-L);

  for (int i=0; i<L; ++i) cin >> left[i];
  for (int i=L; i<=R; ++i){
    int x; cin >> x;
    left[i] = x;
    right[i-L] = x;
  }
  for (int i=R+1; i<N; ++i) {
    cin >> right[i-L];
  }

  sort(left.begin(), left.end());
  sort(right.begin(), right.end());

  int minL=0, minR=0;
  for (int i=0; i < (R-L)+1; ++i){
    minL += left[i];
    minR += right[i];
  }

  cout << min(minL, minR) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}