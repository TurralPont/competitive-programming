#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

bool alive(int health, int lives, vector<int> & objects){

  int act = health;
  for (int x : objects){
    act = min(health, act + x);

    if (act <= 0){
      act = min(health, health + x);
      lives--;

      if (lives <= 0 || act <= 0) return false;
    }
  }

  return (lives > 0);
}

bool solve(){
  int K, N; cin >> K >> N;
  if (!cin) return false;

  vector<int> objects(N);
  for (int & x : objects) cin >> x;

  int l = 0, r = INF, mid;
  while (l + 1 < r){
    mid = (l+r) / 2;

    if (alive(mid, K, objects)){
      r = mid;
    } else {
      l = mid;
    }
  }

  cout << r << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}