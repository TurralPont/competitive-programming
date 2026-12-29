#include <iostream>
#include <vector>
#include <algorithm>

using namespace std; // shitty problem tbh

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  bool no = true;
  for (int i=1; i<N; ++i){
    if (a[i-1] != a[i]){
      no = false;
      break;
    }
  }

  if (no){
    cout << "0\n";
    return;
  }

  int mn = a[0];
  for (int n : a) mn = min(mn, n);

  int pos, pos2;
  int ix=N-1;
  while(ix >= 0 && a[ix] == mn) --ix;

  for (int i=(ix+1) % N; i != ix; i = (i+1) % N){
    if (a[i] == mn){
      pos = i;
      break;
    }
  }

  for (int i= (ix == 0 ? N-1 : ix-1); i != ix; i = (i == 0 ? N-1 : i-1)){
    if (a[i] == mn){
      pos2 = i;
      break;
    }
  }  

  bool fwd=true; 
  int prev = a[pos];
  for (int i=(pos+1) % N; i != pos; i = (i+1)%N){
    if (prev > a[i]) {
      fwd = false;
      break;
    }

    prev = a[i];
  } 
  
  bool rev=true; 
  prev = a[pos2];
  for (int i=(pos2 == 0 ? N-1 : pos2-1); i != pos2; i = (i == 0 ? N-1 : i-1)){
    if (prev > a[i]) {
      rev = false;
      break;
    }

    prev = a[i];
  } 

  if (!rev && !fwd){
    cout << "-1\n";
    return;
  }

  if (fwd && pos == 0){
    cout << "0\n";
    return;
  }
  if (rev && pos2 == N-1){
    cout << "1\n";
    return;
  }

  int res = N+1;

  if (rev){
    int op1 = pos2 + 2; // 2 1 5 4 3 - 3 4 5 1 2
    int op2 = N - pos2; 

    res = min(res, min(op1, op2));
  } 
  if (fwd){ // 5 1 2 3 - 3 2 1 5
    int op1 = N - pos; 
    int op2 = pos + 2; 

    res = min(res, min(op1, op2));
  } 

  cout << res << '\n';
} 

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}