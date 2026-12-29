#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

void solve(){
  string num; cin >> num;
  int N = num.size();

  vector<int> a(N), b(N);
  int res = 0;
  
  for (int i=N-1; i>=0; --i){
    int p = num[i] - '0' - res;
    res = 0;

    if (i == 0 && p<=0) break; 

    if (p <= 0) {
      p+=10;
      res = 1;
    }

    if (p == 10){
      if (i == N-1 || a[i+1] == 1 || b[i+1] == 9){ // this cost me €500 in the OIE25 T_T <-- (sad face) (the "|| b[i+1] == 9" part)
        a[i] = 9;
        b[i] = 1;
      } else {
        a[i] = 1;
        b[i] = 9;
      }
    } else {
      if (i == N-1 || a[i+1] == 0 || b[i+1] == p){ // here I did it right :(
        a[i] = p;
        b[i] = 0;
      } else {
        a[i] = 0;
        b[i] = p;
      }
    }
  }

  int ix = 0;
  while(ix < N-1 && a[ix] == 0) ++ix;
  for (int i=ix; i<N; ++i){
    cout << a[i];
  } cout << ' ';

  ix = 0;
  while(ix < N-1 && b[ix] == 0) ++ix;
  for (int i=ix; i<N; ++i){
    cout << b[i];
  } cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}