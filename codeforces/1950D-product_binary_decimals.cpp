#include <iostream>
#include <vector>

using namespace std;

vector<int> binaries;

int pot(int a, int b){ // b <= 5
  int res = 1;
  while(b--){
    res *= a;
  }
  return res;
}

bool isProduct(int n){
  if (n == 1) return true;

  for (int b : binaries){
    if (n % b == 0 && isProduct(n / b)){
      return true;
    }
  }

  return false;
}

void solve(){
  int N; cin >> N;

  cout << (isProduct(N) ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  for (int i=2; i <= (1<<5); ++i){
    int num=0;
    for (int j=0; j < 6; ++j){
      if (i & (1<<j)){
        num += pot(10, j);
      }
    }

    binaries.push_back(num);
  }

  int T; cin >> T;
  while(T--) solve();
  return 0;
}