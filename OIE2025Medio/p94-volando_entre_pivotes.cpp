#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9 + 7;

bool solve(){
 int N, M; cin >> N >> M;
 if (N == 0 && M == 0) return false;

  // an = sum (k=0 -> M) a(N-k)
  vector<int> vec(N); vec[0] = 1;

  for (int i=1; i<N; ++i){
    int actual=0;
    for (int j=0; j<=M && i-j > 0; ++j){
      actual += vec[i-j-1] % MOD;
    }

    vec[i] = actual % MOD;
  }

  cout << vec[N-1] << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}