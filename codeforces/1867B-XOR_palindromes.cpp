#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;

  string s; cin >> s;

  int need=0;
  for (int i=0; i<N/2; ++i){
    if (s[i] != s[N-i-1]) ++need;
  }

  vector<bool> res(N+1, false);
  for (int i=need; i<= N - need; i+=1 + (N%2 == 0)){
    res[i] = true;
  }

  for(int n : res) cout << n;
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}