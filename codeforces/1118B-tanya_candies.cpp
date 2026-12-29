#include <iostream>
#include <vector>

using namespace std;

int main(){
  int N; cin >> N;
  vector<int> candy(N);
  int evenR=0, oddR=0, evenL=0, oddL=0;
  for (int i=0; i<N; ++i){
    cin >> candy[i];
    if (i % 2 == 0) evenR+=candy[i];
    else oddR += candy[i];
  }

  int res = 0;
  for (int i=0; i<N; ++i){
    if (i%2 == 0){
      evenR -= candy[i];
    } else {
      oddR -= candy[i];
    }

    if (oddR + evenL == oddL + evenR) res++;

    if (i%2 == 0){
      evenL += candy[i];
    } else {
      oddL += candy[i];
    }
  }

  cout << res << '\n';
  return 0;
}