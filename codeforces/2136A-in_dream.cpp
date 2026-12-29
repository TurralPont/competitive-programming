#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool possible(int a, int b){
  if (a < b) swap(a,b);
  if (b < 0) return false;
  // ceil(a / b) <= 4

  return a <= 2*(b+1); 
}

void solve(){
  int a,b,c,d; cin >> a >> b >> c >> d;

  cout << (possible(a,b) && possible(c-a, d-b) ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}