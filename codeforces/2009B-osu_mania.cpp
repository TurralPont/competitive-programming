#include <iostream>
#include <stack>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;

  stack<int> responses;
  for (int i=0; i<N; ++i){
    string row; cin >> row;
    for (int i=0; i<4; ++i){
      if (row[i] == '#'){
        responses.push(i+1);
        break;
      }
    }
  }

  cout << responses.top(); responses.pop();
  while(!responses.empty()){
    cout << ' ' << responses.top(); responses.pop();
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}