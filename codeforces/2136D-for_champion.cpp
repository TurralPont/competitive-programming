#include <iostream>
#include <vector>
#include <algorithm>

using namespace std; // no idea

#define int long long
#define pi pair<int,int>

const int MX = 1e9;

int ask(char d, int k){
  cout << "? " << d << ' ' << k << endl << flush;

  int res; cin >> res;
  if (res == -1) exit(0);

  return res;
}

void solve(){
  int N; cin >> N;

  vector<pi> a(N);
  for (int i=0; i<N; ++i){
    int x, y; cin >> x >> y;

    a[i] = pi(x,y);
  }

  ask('L', MX);
  ask('L', MX);
  ask('D', MX); // X' = X - 2MX; Y' = Y - 2MX
  int k1 = ask('D', MX); // min(x + y) - X - Y + 4MX = k1
  
  ask('U', MX);
  ask('U', MX);
  ask('U', MX); // X' = X - 2MX; Y' = Y + 2MX
  int k2 = ask('U', MX); // min(x - y) - X + Y + 4MX = k2


  int mnK1=2*MX, mnK2=2*MX;
  for (int i=0; i<N; ++i){
    int act1 = a[i].first + a[i].second;
    int act2 = a[i].first - a[i].second;

    mnK1 = min(mnK1, act1);
    mnK2 = min(mnK2, act2);
  } 

  int X = (mnK1 + mnK2 + 8*MX - k1 - k2)/2;
  int Y = X - 4*MX + k2 - mnK2;

  cout << "! " << X << ' ' << Y << endl << flush;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}