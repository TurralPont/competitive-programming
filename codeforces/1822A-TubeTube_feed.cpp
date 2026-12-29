#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N, T; cin >> N >> T;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;

  int mx = -1, pos=-2;
  for (int i=0; i<N; ++i){
    if (a[i]+i <= T && b[i] > mx){
      mx = b[i];
      pos = i;
    }
  }

  cout << pos+1 << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}