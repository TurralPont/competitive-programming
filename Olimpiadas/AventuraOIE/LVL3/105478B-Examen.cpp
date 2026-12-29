#include <iostream>
#include <vector>
#include <string>

using namespace std; 

#define int long long

void solve(){
  int N; cin >> N;
  string str; cin >> str;

  int l=0, r=N-1;
  while(l < N && str[l]=='?') ++l;
  while(r >= 0 && str[r]=='?') --r;

  int res = 0;
  for (int i=l; i<=r; ++i){
    if (str[i] != '?'){
      ++res;
    } else if (str[i-1] != '?' && str[i-1] != str[i+1]){
      ++res;
    } 
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}