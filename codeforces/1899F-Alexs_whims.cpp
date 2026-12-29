#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, Q; cin >> N >> Q;

  vector<int> d(Q);
  for (int & x : d) cin >> x;

  for (int i=0; i<N-1; ++i){
    cout << i+1 << ' ' << i+2 << '\n';
  }

  int pos = N-1; // actual distance 
  for (int dis : d){
    if (dis == pos){
      cout << "-1 -1 -1\n";
      continue;
    }

    cout << N << ' ' << pos << ' ' << dis << '\n';
    pos = dis;
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}