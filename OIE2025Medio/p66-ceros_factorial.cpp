#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;

  int zeros = 0, d = N/5;
  while(d){
    zeros+=d;
    d/=5;
  }
  
  cout << zeros << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}