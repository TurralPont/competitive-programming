#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N == 0) return false;

  int res = 0;
  bool half = false;
  for (int i=0; i<N; ++i){
    int M; cin >> M;
    vector<int> x(M), y(M);

    for (int j=0; j<M; ++j){
      cin >> x[j] >> y[j];
    }

    int sum = 0;
    for (int j=0; j<M; ++j){
      sum += x[j]*y[(j+1) % M];
      sum -= y[j]*x[(j+1) % M];
    }

    sum = abs(sum);

    if (sum % 2 != 0){
      if (half) ++res;

      half = !half;
    }
    res += (int)(sum / 2);
  }

  cout << res << (half ? ".5\n" : "\n");
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}