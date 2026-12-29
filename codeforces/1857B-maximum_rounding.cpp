#include <iostream>
#include <string>

using namespace std;

#define int long long
#define pi pair<int,int>

int pot(int a, int b){
  if (b==0) return 1;

  int x = pot(a, b/2);

  if (b%2==0){
    return x*x;
  } else {
    return x*x*a;
  }
}

void solve(){
  string N; cin >> N;

  for (int i=N.size()-1; i>0; --i){
    if (N[i] >= '5'){
      N[i-1]++;
      N[i] = 'X';
    }
  }

  if (N[0] >= '5'){
    cout << '1';
    N[0] = 'X';
  }

  for (int i=0; i<N.size(); ++i){
    if (N[i] == 'X'){
      for (int j=i; j<N.size(); ++j) {
        cout << '0';
      }
      break;
    }

    cout << N[i];
  }

  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}