#include <iostream>
#include <vector>

using namespace std;

#define int long long

bool isPossible(int k, int l, int t, int n, int P){
  int tasks = (n + 6) / 7;

  int points = k * l + min(2*k, tasks) * t;

  return points >= P;
}

void solve(){
  int N, P, L, T; cin >> N >> P >> L >> T;

  int l=0, r = N+1, mid;
  while(l+1 < r){
    mid = (l+r)/2;
    
    if (isPossible(mid, L, T, N, P)){
      r = mid;
    } else {
      l = mid;
    }
  }

  cout << N - r << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}