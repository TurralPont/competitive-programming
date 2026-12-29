#include <iostream>
#include <map>

using namespace std;

#define int long long

void solve(){
  int N, Q; cin >> N >> Q;

  map<int, int> mx, mn;
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    mx[x] = i;
    if (!mn.count(x)) mn[x] = i;
  }

  while (Q--){
    int a, b; cin >> a >> b;

    cout << (mn.count(a) && mx.count(b) && mn[a] <= mx[b] ? "YES\n" : "NO\n");
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}