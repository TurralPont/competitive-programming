#include <iostream>
#include <vector>

using namespace std;

bool ask(int x, int y){
  cout << "? " << x << ' ' << y << endl;

  int res; cin >> res;
  return res;
}

bool solve(){
  int N, M; cin >> N >> M;
  if (N==0 && M==0) return false;

  int X, Y;

  int l=0, r=N, mid;
  while(l+1 < r){
    mid = (l+r)/2;

    if (ask(mid, M)){
      r = mid;
    } else {
      l = mid;
    }
  }
  X = r;

  l=0, r=M;
  while(l+1 < r){
    mid = (l+r)/2;

    if (ask(N, mid)){
      r = mid;
    } else {
      l = mid;
    }
  }
  Y = r;

  cout << "=> " << X << ' ' << Y << endl;
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}