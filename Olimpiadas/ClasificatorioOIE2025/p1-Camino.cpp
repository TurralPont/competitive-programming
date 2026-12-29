#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

const int N=0, S=2, E=1, O=3;

void solve(){
  int n; cin >> n;
  
  bool dir[4] = {false, false, false, false};

  long long total=0;
  long long vecX=0, vecY=0;
  
  for (int i=0; i<n; ++i){
    char d; int e;
    cin >> d >> e;

    if (e == -1){
      if (d == 'N') dir[N] = true;
      else if (d == 'S') dir[S] = true;
      else if (d == 'E') dir[E] = true;
      else if (d == 'O') dir[O] = true;
    }

    e = max(e, 1);

    total += e;
    if (d == 'N'){
      vecY += e;
    } else if (d =='S'){
      vecY -= e;
    } else if (d == 'O'){
      vecX -= e;
    } else if (d == 'E'){
      vecX += e;
    }
  }

  if ((vecY > 0 && !dir[S]) || (vecY < 0 && !dir[N]) || (vecX > 0 && !dir[O]) || (vecX < 0 && !dir[E])){
    cout << "-1 -1\n";
    return;
  }

  cout << total + abs(vecX) + abs(vecY) << ' ';

  if ((dir[0] && dir[2]) || (dir[1] && dir[3])){
    cout << "-1\n";
    return;
  }
  
  cout << total + abs(vecX) + abs(vecY) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}