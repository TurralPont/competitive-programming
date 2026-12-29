#include <iostream>
#include <vector>

using namespace std;

bool kalindorme(int l, int r, int k, vector<int> & a){
  while(l<=r){
    if (a[l] == a[r]){
      l++; --r;
    } else if (a[l] == k){
      ++l;
    } else if (a[r] == k){
      --r;
    } else {
      return false;
    }
  }

  return true;
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  for (int i=0; i<N/2; ++i){
    if (a[i] == a[N-i-1]) continue;

    bool cond = kalindorme(i+1, N-i-1, a[i], a) ||  kalindorme(i, N-i-2, a[N-i-1], a);
    cout << (cond ? "YES\n" : "NO\n");
    return;
  }
  
  cout << "YES\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}