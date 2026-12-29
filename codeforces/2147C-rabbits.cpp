#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  string s; cin >> s;

  for (int i=0; i<N; ++i){
    if (s[i] == '1') continue;

    int a='1', b='0', c='0', d='1';
    if (i-2 >= 0) a = s[i-2];
    if (i-1 >= 0) b = s[i-1];
    if (i+1 < N) c = s[i+1];
    if (i+2 < N) d = s[i+2];

    if (b != '1' || c != '1') continue;

    if (a != '0' && d != '0'){ 
      cout << "NO\n";
      return;
    }

    if (a != '0' && i+2 < N){
      s[i+2] = '2'; // 2 --> facing left
    }
  }

  cout << "YES\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}