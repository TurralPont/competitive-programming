#include <iostream>
#include <vector>
#include <stack>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<int> cuchillos(N);
  for (int & x : cuchillos) cin >> x;

  int mx = 0;
  int actual = 0, prev = cuchillos[0];
  for (int i=1; i<N; ++i){
    if (prev >= cuchillos[i]){
      actual++;
    } else {
      mx = max(mx, actual+1); // + la que pierde
      actual = 1;
      prev = cuchillos[i];
    }
  }
  mx = max(mx, actual);

  cout << mx << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}