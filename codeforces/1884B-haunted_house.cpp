#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  string a; cin >> a;
  reverse(a.begin(), a.end());

  int ops=0, j=0;
  for (int i=0; i<N; ++i){
    j = max(i, j);

    while(j < N && a[j] == '1'){
      j++;
    }

    if (j==N){
      for (int k=i; k<N; ++k){
        cout << "-1 ";
      }
      break;
    }

    ops += j-i; ++j;
    cout << ops << ' ';
  }


  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}