#include <iostream>
#include <vector>

using namespace std; // prueva

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  if ((a[0] == 0 && a[1] != 1) || (a[N-1] == 0 && a[N-2] != 1)){
    cout << "YES\n";
    return;
  }

  int z=0;
  for (int n : a) if (n==0) z++;

  if (z == 0){
    cout << "YES\n";
    return;
  }

  for (int i=1; i+1 < N; ++i){
    if (a[i] == 0 && (a[i-1] != 1 || a[i+1] != 1)){
      cout << "YES\n";
      return;
    }
  }

  cout << "NO\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}