#include <iostream>

using namespace std;

void solve(){
  int N, K; cin >> N >> K;

  if (K == (1+N)/2){
    cout << "1\n1\n";
    return;
  }
  if (K==1 || K==N){
    cout << "-1\n";
    return;
  }
  
  // 1 2 3 4 5 6 7 8 9 10

  bool left = (K - 1) >= (N - K);
  int d = max(K-1, N-K) - min(K-1, N-K);

  if (d % 2 != 0){
    cout << "2\n";
    cout << 1 << ' ' << (left ? d+1 : N-d+1) << '\n';
  } else {
    cout << "3\n";
    cout << 1 << ' ';
    if (left){
      cout << d+2 << ' ' << N << '\n';
    } else {
      cout << 2 << ' ' << N-d << '\n';
    }
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}