#include <iostream>
#include <deque>

using namespace std;

void solve(){
  int N; cin >> N;

  deque<int> dq;
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    dq.push_back(x);
  }

  int ix=0;
  while(!dq.empty()){
    int r = dq.front(), l = dq.back();

    if (ix % 2 == 0){
      if (r < l){
        cout << 'L';
        dq.pop_front();
      } else {
        cout << 'R';
        dq.pop_back();
      }
    } else {
      if (r > l){
        cout << 'L';
        dq.pop_front();
      } else {
        cout << 'R';
        dq.pop_back();
      }
    }

    ++ix;
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}