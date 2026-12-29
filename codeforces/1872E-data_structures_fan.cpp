#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  string s; cin >> s;

  int res[2] = {0, 0};
  for (int i=0; i<N; ++i){
    int b = s[i]-'0';
    res[b] ^= a[i];
  }

  vector<int> RXQ(N+1); RXQ[0] = 0;
  for (int i=1; i<=N; ++i){
    RXQ[i] = RXQ[i-1] ^ a[i-1];
  }

  int Q; cin >> Q;
  while(Q--){
    int tp; cin >> tp;

    if (tp == 1){
      int l, r; cin >> l >> r;
      --l; --r;

      int xr = RXQ[r+1] ^ RXQ[l]; // a XOR b XOR b = a

      res[0] ^= xr;
      res[1] ^= xr;
    } else {
      int g; cin >> g;

      cout << res[g] << ' ';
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