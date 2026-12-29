#include <iostream>
#include <vector>

using namespace std;

const int MAX = 20000+2;

vector<int> dp(MAX, -1);

bool sePuede(int num){
  if (num == 1) return true;
  if (num < 1) return false;

  if(dp[num]!= -1) return dp[num];

  if (num % 3 != 0){
    return dp[num] = sePuede(num-5);
  } 

  return dp[num] = (sePuede(num/3) || sePuede(num-5));
}

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  cout << (sePuede(N) ? "SI\n" : "NO\n");

  return true;
}

int main(){
  while(solve());
  return 0;
}