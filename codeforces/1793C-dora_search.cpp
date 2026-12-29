#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> perm(N);
  vector<bool> inside(N+1, true);
  for (int & x : perm) cin >> x;

  int ixMin = 1, ixMax = N;
  int l=0, r=N-1;

  while(l <= r){
    bool perfec = true;

    if (perm[l] == ixMin){
      perfec = false;
      l++; inside[ixMin] = false;

      while(!inside[ixMin]) {
        if (ixMin == N){
          cout << "-1\n";
          return;
        }
        ixMin++;
      }
    } else if (perm[l] == ixMax){
      perfec = false;
      l++; inside[ixMax] = false;

      while(!inside[ixMax]) {
        if (ixMax == 0){
          cout << "-1\n";
          return;
        }
        ixMax--;
      }
    }

    if (perm[r] == ixMin){
      perfec = false;
      r--; inside[ixMin] = false;

      while(!inside[ixMin]) {
        if (ixMin == N){
          cout << "-1\n";
          return;
        }
        ixMin++;
      }
    } else if (perm[r] == ixMax){
      perfec = false;
      r--; inside[ixMax] = false;

      while(!inside[ixMax]) {
        if (ixMax == 0){
          cout << "-1\n";
          return;
        }
        ixMax--;
      }
    }

    if (perfec){
      cout << l +1 << ' ' << r + 1 << '\n';
      return;
    }
  }

  cout << "-1\n";
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}