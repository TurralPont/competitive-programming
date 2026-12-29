#include <iostream>

using namespace std;

void solve(){
  int l, r; cin >> l >> r;

  if (l==1 && r==1) {
    cout << "1\n";
    return;
  }

  cout << r - l << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}