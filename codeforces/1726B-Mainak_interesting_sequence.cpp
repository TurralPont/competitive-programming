#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;

  if (M < N || (N % 2 == 0 && M%2 == 1)){
    cout << "NO\n";
    return;
  }

  cout << "YES\n";

  if (N==1){
    cout << M << '\n';
    return;
  }

  for (int i=0; i<N-2; ++i) cout << 1 << ' ';
  if (N % 2 == 1){
    cout << 1 << ' ' << M - (N-1) << '\n';
  } else {
    cout << (M - (N-2))/2 << ' ' << (M - (N-2))/2 << '\n';
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}