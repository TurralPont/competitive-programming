#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  int p2 = (1<<N);
  vector<bool> chosen(p2, false);

  cout << p2 - 1; chosen[p2-1] = true;
  for (int i=N-1; i>0; i--){
    int lead = N-i;
    for (int j=0; j<(1<<lead); ++j){
      int x = (j << i) + (1<<i)-1;

      if (chosen[x]) continue;

      chosen[x] = true;
      cout << ' ' << x;
    }
  }

  for (int i=0; i<p2; ++i){
    if (!chosen[i]){
      cout << ' ' << i;
    }
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}