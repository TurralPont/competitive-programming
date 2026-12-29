#include <iostream>

using namespace std;

int inverse(int num, int N){
  return num ^ (N-1);
}

void solve(){
  int N, K; cin >> N >> K;

  if (N==4 && K==3){
    cout << "-1\n";
    return;
  }

  if (K == N-1){
    // N-1 el 0 con cualquiera, N/2 -1 va con N/2.
    // Emparejamos N/2 con otro cualquiera y el 0 para la pareja del cuqlquiera 
    cout << N-1 << ' ' << N/2 - 1 << '\n';
    cout << N/2 << ' ' << N/2 + 1 << '\n';
    cout << inverse(N/2+1, N) << ' ' << 0 << '\n';

    for (int i=1; i<N/2-1; ++i){
      if (i == inverse(N/2+1, N)) continue;

      cout << i << ' ' << inverse(i, N) << '\n';
    }
    return;
  }

  cout << K << ' ' << N-1 << '\n';
  if (K !=0) cout << inverse(K, N) << ' ' << 0 << '\n';
  for (int i=1; i<N/2; ++i){
    if (i == K || i == inverse(K, N)) continue;

    cout << i << ' ' << inverse(i, N) << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}