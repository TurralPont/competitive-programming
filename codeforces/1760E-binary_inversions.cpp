#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int res = 0, actual = 0;
  for (int i=0; i<N; ++i){
    if (a[i] == 1){
      ++actual;
    } else {
      res += actual;
    }
  }

  bool fir=true;
  actual = 0;
  int aux = 0;
  for (int i=0; i<N; ++i){
    if (a[i] == 1){
      ++actual;
    } else {
      if (fir){
        ++actual;
        fir = false;
      } else {
        aux += actual;
      }
    }
  }

  res = max(res, aux);

  for (int i = N-1; i>=0; --i) {
    if (a[i] == 1){
      a[i] = 0;
      break;
    }
  }

  actual = 0;
  aux = 0;
  for (int i=0; i<N; ++i){
    if (a[i] == 1){
      ++actual;
    } else {
      aux += actual;
    }
  }

  cout << max(aux, res) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}