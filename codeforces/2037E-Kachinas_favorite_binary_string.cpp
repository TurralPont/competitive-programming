#include <iostream>

using namespace std;

int ask(int l, int r){
  cout << "? " << l << ' ' << r << endl;

  int ans; cin >> ans;
  return ans;
}

void solve(){
  int N; cin >> N;
  string res(N, '-');

  int l=1, r=2; 
  int num = ask(l,r);
  while(r < N && num == 0){
    ++r;
    num = ask(l,r);
  }
  if (r == N && num == 0){
    cout << "! IMPOSSIBLE" << endl;
    return;
  }

  for (int j=0; j< r-1-num; ++j){
    res[j] = '1';
  }
  for (int j=r-num-1; j < r-1; ++j){
    res[j] = '0';
  }
  res[r-1] = '1'; ++r;

  int prev;
  while(r <= N){
    prev = num;
    num = ask(l, r);
   
    if (num > prev){
      res[r-1] = '1';
    } else {
      res[r-1] = '0';
    }
    ++r;
  }

  cout << "! " << res << endl;
}
// 1110010110

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}