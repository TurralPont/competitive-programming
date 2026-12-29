#include <iostream>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  int a=0, b=0, c=0, d=0;
  int sum = 0;
  for (int i=1; sum<N; ++i){
    int n = min(i, N-sum);

    if ((i/2) % 2 == 0){
      a += (sum + n + 1) / 2 - (sum + 1) / 2; // ceil
      b += (sum + n) / 2 - sum / 2; // floor
    } else {
      c += (sum + n + 1) / 2 - (sum + 1) / 2;
      d += (sum + n) / 2 - sum / 2;
    }

    sum += n;
  }
  

  cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}