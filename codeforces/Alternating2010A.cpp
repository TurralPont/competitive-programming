#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(){
  int N; cin >> N;

  int total = 0;
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    if (i % 2 == 1) x = -x;
    total += x;
  }

  cout << total << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}