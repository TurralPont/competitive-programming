#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N, K; cin >> N >> K;
  string s; cin >> s;

  int mxSz=0, currSz=0; 
  for (int i=0; i<N; ++i){
    if (s[i] == '0'){
      mxSz = max(currSz, mxSz);
      currSz=0;
    } else {
      currSz++;
    }
  }
  mxSz = max(currSz, mxSz);

  if (mxSz >= K) {
    cout << "NO\n";
    return;
  }

  cout << "YES\n";
  int l = 1, r = N;
  for (int i=0; i<N; ++i){
    if (s[i] == '0'){
      cout << r << ' ';
      --r;
    } else {
      cout << l << ' ';
      ++l;
    }
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}