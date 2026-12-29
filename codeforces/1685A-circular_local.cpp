#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(){
  int N; cin >> N;
  
  vector<int> a(N);
  for (int & x : a) cin >> x;

  if (N%2 == 1){
    cout << "NO\n";
    return;
  }

  sort(a.begin(), a.end());

  vector<int> res;
  for (int i=0; i<N/2; ++i){
    res.push_back(a[i]);
    res.push_back(a[N/2 + i]);
  }

  a = res;
  for (int i=1; i<a.size()-1; ++i){

    if (((a[i-1] > a[i]) != (a[i+1] > a[i])) || a[i-1] == a[i]){
      cout << "NO\n";
      return;
    }
  }

  if (a[N-1] <= a[0] || a[N-1] == a[N-2]){
    cout << "NO\n";
    return;
  }

  cout << "YES\n";
  for (int n : res) cout << n << ' ';
  cout << '\n';
}

int main(){
  int T; cin >> T;
  while (T--) solve();
  return 0;
}