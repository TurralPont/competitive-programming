#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int maxLength(vector<int> a, int N){
  vector<int> LBS(N, 0); // longest bitonic sequence (i think)

  vector<int> LIS;
  for (int i=0; i<N; ++i){
    vector<int>::iterator it = upper_bound(LIS.begin(), LIS.end(), a[i]);

    if (it == LIS.end()){
      LIS.push_back(a[i]);
    } else {
      *it = a[i];
    }
    
    LBS[i] += LIS.size();
  }

  LIS.clear();
  for (int i=N-1; i>=0; --i){
    LBS[i] += LIS.size();

    vector<int>::iterator it = upper_bound(LIS.begin(), LIS.end(), a[i]);

    if (it == LIS.end()){
      LIS.push_back(a[i]);
    } else {
      *it = a[i];
    }
  }

  int res=0;
  for (int n : LBS) res = max(res, n);
  return res;
}

void solve(){
  int N; cin >> N;

  vector<int> a(N), an(N);
  for (int & x : a) cin >> x;
  for (int i=0; i<N; ++i) an[i] = -a[i];

  int len = max(maxLength(a, N), maxLength(an, N));

  cout << N - len << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}