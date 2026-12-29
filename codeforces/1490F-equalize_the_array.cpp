#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  sort(a.begin(), a.end());
  vector<int> b;

  int ix=0;
  while (ix < N){
    int act=1; ++ix;
    while(ix < N && a[ix] == a[ix-1]){
      ++ix;
      ++act;
    }
    b.push_back(act);
  }

  sort(b.begin(), b.end());
  int M = b.size();
  vector<int> sumL(M, 0);
  for (int i=1; i<M; ++i){
    sumL[i] = sumL[i-1] + b[i-1];
  }
  vector<int> sumR(M, 0); sumR[M-1] = b[M-1];
  for (int i=M-2; i>=0; --i){
    sumR[i] = sumR[i+1] + b[i];
  }

  int res = 1e9;
  for (int i=0; i<M; ++i){
    int C = b[i];
    int actual = sumL[i] + sumR[i] - C*(M-i);
    res = min(res, actual);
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