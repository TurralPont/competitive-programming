#include <iostream>
#include <set>

using namespace std;

void solve(){
  int N; cin >> N;

  for (int i=0; i<N/2; ++i){
    cout << i+1 << ' ' << N-i << ' ';
  }
  if (N % 2 == 1){
    cout << N/2+1;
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