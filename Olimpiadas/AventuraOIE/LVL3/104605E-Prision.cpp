#include <iostream>
#include <vector>

using namespace std;

int ask(int i){
  cout << "? " << i << endl;
  int res; cin >> res;
  return res;
}

void solve(){
  int N; cin >> N;

  int ans = 0;
  int k =  1;
  while((k << 1) <= N) k <<= 1;
  ans = ask(0) | ask(N-1) | ask(k-1) | ask(N-k);

  cout << "! " << ans << endl;
  char stat; cin >> stat;
  if (stat == '-') exit(0);
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}