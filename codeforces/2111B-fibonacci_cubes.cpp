#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N, M; cin >> N >> M;

  vector<int> f(12); 
  f[1] = 1;
  f[2] = 2;
  for (int i=3; i<12; ++i) f[i] = f[i-1] + f[i-2];

  int w0 = f[N], l0 = f[N], h0 = f[N+1];
 
  while(M--){
    int w, l, h; cin >> w >> l >> h; // WLOG w <= l <= h
    if (w > l) swap(w, l);
    if (l > h) swap(l, h);

    if (w0 <= w && l0 <= l && h0 <= h){
      cout << '1';
    } else {
      cout << '0';
    }
  } 
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}