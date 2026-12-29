#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  string N; int K;
  cin >> N >> K;

  reverse(N.begin(), N.end());

  int del=0;
  for (int i=0; i< (int)N.size(); ++i){
    if (i - del >= K) {
      cout << del << '\n';
      return;
    }

    if (N[i] != '0') ++del;
  }

  cout <<(int)N.size() - 1 << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}