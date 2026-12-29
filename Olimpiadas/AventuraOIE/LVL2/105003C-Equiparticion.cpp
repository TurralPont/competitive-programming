#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

#define pi pair<int,int>
#define pii pair<pi,int> 
// i think I should use more struct

void solve(){
  int N; cin >> N;

  int total = 0;
  vector<pi> posX(N), posY(N); // idc abt memory
  vector<pii> pos(N);
  for (int i=0; i<N; ++i){
    int x, y, v; cin >> x >> y >> v;
    
    total+=v;
    posX[i] = pi(x,v);
    posY[i] = pi(y,v);
    pos[i] = pii(pi(x,y), v);
  }

  if (total % 4 != 0){
    cout << "0\n";
    return;
  }

  sort(posX.begin(), posX.end());
  sort(posY.begin(), posY.end());
  
  int x1, x2, y1, y2;

  int actual = 0;
  for (int i=0; i<N; ++i){
    actual += posX[i].second;

    if (actual == total / 2){
      x1 = posX[i].first;
      x2 = posX[i+1].first;
      break;
    } else if (actual >= total / 2){
      cout << "0\n";
      return;
    }
  }

  actual = 0;
  for (int i=0; i<N; ++i){
    actual += posY[i].second;

    if (actual == total / 2){
      y1 = posY[i].first;
      y2 = posY[i+1].first;
      break;
    } else if (actual >= total / 2){
      cout << "0\n";
      return;
    }
  }

  int res = (x2-x1)*(y2-y1);
  int a=0, b=0, c=0, d=0;
  for (int i=0; i<N; ++i){
    int x = pos[i].first.first, y = pos[i].first.second;
    int v = pos[i].second;

    if (x <= x1 && y <= y1){
      a += v;
    } else if (x > x1 && y <= y1){
      b += v;
    } else if (x <= x1 && y > y1){
      c += v;
    } else {
      d += v;
    }
  }

  if (a == b && b==c && c == d){
    cout << res << '\n';
  } else {
    cout << "0\n";
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}