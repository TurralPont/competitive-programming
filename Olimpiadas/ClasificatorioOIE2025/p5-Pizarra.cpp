#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 1e9; // No cuenta el duplicar numeros

void solve(){
  int N, M, L, R; cin >> N >> M >> L >> R;

  vector<int> A(N), B(M);
  for (int & x : A) cin >> x;
  for (int & x : B) cin >> x;

  sort(A.begin(), A.end());
  sort(B.begin(), B.end());

  int price=0;
  int i=0;
  vector<int>::iterator itR = A.begin();

  int indL = 0;
  while(i < M){
    itR = upper_bound(itR, A.end(), B[i]);
    vector<int>::iterator itL = itR-1;

    while(i < M && B[i] <= *itR) {
      int res = INF;

      if (itR != A.begin()){
        res = min(res, (B[i] - *itL) * R);
      } 
      if (itL != A.end()){
        res = min(res, (*itR - B[i]) * L);
      }
      
      price+=res;
      ++i;
    }
  }

  cout << price << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}