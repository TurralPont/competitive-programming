#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<int> RSQ(N); RSQ[0] = a[0];
  for (int i=1; i<N; ++i) RSQ[i]=a[i]+RSQ[i-1];

  for (int l=0; l<N; ++l){
    int izq = RSQ[l]%3;
    for (int r=l+1; r<N; ++r){
      int mid = (RSQ[r]-izq)%3;
      int dcha = (RSQ[N-1]-mid-izq)%3;

      if ((izq == mid && mid == dcha) || (izq != mid && mid != dcha && izq != dcha)){
        cout << l+1 << ' ' << r+1 << '\n';
        return;
      }
    }
  }

  cout << "0 0\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}