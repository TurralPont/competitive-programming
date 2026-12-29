#include <iostream>
#include <string>

using namespace std;

void nextChar(int ix, string & str, int N, int K){
  if (K == 0 || ix >= N) return;
  char mn='z'+1; int pos=-1;
  
  for (int i=ix; N - i >= K; ++i){ // N - (i+1) >= K-1
    if (str[i] < mn){
      mn = str[i];
      pos = i;
    }
  }
  cout << mn; // abcdfghf 1 4
  nextChar(pos+1, str, N, K-1);
}

void solve() {
  int N, K; cin >> N >> K;
  string str; cin >> str;

  nextChar(0, str, N, K);
  cout << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
