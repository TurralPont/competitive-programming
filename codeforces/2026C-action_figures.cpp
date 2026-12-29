#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;
  string str; cin >> str;

  int res = N*(N+1)/2;
  int nec=0;
  for (int i=N-1; i>nec; --i){
    if (str[i] == '0') {
      nec = max(0LL, nec-1);
      continue;
    }

    res -= i+1;
    ++nec;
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