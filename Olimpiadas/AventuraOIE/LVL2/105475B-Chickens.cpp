#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int getFriends(int K, vector<int> & chickens){
  int N = chickens.size();
  int total = 0;

  int prev = chickens[0];
  int actual = 1;
  for (int i=1; i<N; ++i){
    if (chickens[i] - prev > K){
      total += actual * (actual-1) / 2;
      actual = 0;
    } 

    ++actual;
    prev = chickens[i];
  }
  total += actual * (actual - 1) / 2;

  return total;
}

void solve(){
  int N, A; cin >> N >> A;

  vector<int> chickens(N);
  for (int & x : chickens) cin >> x;
  sort(chickens.begin(), chickens.end());

  int l = 0, r = chickens.back() - chickens.front() + 1;
  int mid;
  while(l + 1 < r){
    mid = (l+r) / 2;

    int res = getFriends(mid, chickens);
    if (res < A){
      l = mid;
    } else {
      r = mid;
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