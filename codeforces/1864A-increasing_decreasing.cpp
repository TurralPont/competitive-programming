#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int X, Y, N; cin >> X >> Y >> N;

  // Y, Y-1, Y-1-2, Y-1-2-3 ..., X
  // a[i] = Y - n * (n+1) / 2

  int n = N-1;
  if (Y - (n*(n+1)/2) < X){
    cout << "-1\n";
    return;
  }

  cout << X;
  for (int i=1; i<N; ++i){
    n = (N-i-1);
    cout << ' ' << Y - (n*(n+1)/2);
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}