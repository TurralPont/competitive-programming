#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

#define pi pair<int,int>

// se puede en O(nlogn) con segment tree pero bueno

void solve(){
  int N; cin >> N;
  
  vector<pi> a(N);
  for (pi & par : a) cin >> par.first >> par.second;

  set<pi> st;
  for (pi par : a) st.insert(par);

  for (pi par : a){
    int l = par.first, r = par.second;

    for (int d=l; d<=r; ++d){
      bool fir = (d > l ? st.count(pi(l,d-1)) : true);
      bool sec = (d < r ? st.count(pi(d+1,r)) : true);

      if (fir && sec){
        cout << l << ' ' << r << ' ' << d << '\n';
        break;
      }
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