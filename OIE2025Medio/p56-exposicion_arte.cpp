#include <iostream>
#include <vector>

using namespace std;

bool isPossible(int P, int K, vector<int> pesos){
  int viajes=1, actual = 0;

  for (int p : pesos){
    if (p > P) return false;
    if (actual+p > P){
      viajes++;
      actual=p;
    } else {
      actual+=p;
    }
  }

  return viajes <= K;
}

bool solve(){
  int N, K; cin >> N >> K;
  if (N==0 && K==0) return false;

  vector<int> pesos(N);
  int l=0, r =0;
  for (int & x : pesos) {
    cin >> x;
    r+=x;
  }

  int mid;
  while(l+1 < r){
    mid = (l+r)/2;

    if (isPossible(mid, K, pesos)){
      r = mid;
    } else {
      l = mid;
    }
  }

  cout << r << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}