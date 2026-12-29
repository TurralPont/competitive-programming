#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K;
  N*=2;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int res = 0;
  for (int n : a) res ^= n;

  if (res >= K){
    cout << "1\n1";
    for (int i=1; i<N; ++i){
      cout << " 1";
    }
    cout << '\n';
    return;
  }

  int c;
  for (int i=0; i<N; ++i){
    if ((res ^ a[i]) >= K){
      c = i;
      break;
    }
  }

  cout << "2\n";
  for (int i=0; i<N; ++i){
    cout << (i == c ? "2 " : "1 ");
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