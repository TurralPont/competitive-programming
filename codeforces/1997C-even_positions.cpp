#include <iostream>
#include <string>
#include <stack>

using namespace std;

void solve(){
  int N; cin >> N;
  string a; cin >> a;

  stack<int> op;

  int total=0;
  for (int i=0; i<N; ++i){
    if (i%2==0){
      if (op.empty()){
        op.push(i);
      } else {
        total += i - op.top();
        op.pop();
      }
    } else {
      if (a[i] == ')') {
        total += i - op.top();
        op.pop();
      }
      else op.push(i);
    }
  }

  cout << total << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}