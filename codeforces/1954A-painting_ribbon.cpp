#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N, M, K; cin >> N >> M >> K;

  int longest = N / M + (N % M != 0);

  cout << (N - longest <= K ? "NO\n" : "YES\n");
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}