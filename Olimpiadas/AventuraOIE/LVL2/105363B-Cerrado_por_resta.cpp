#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// ESTE LO HICE YO DE VERDAD (tras pensar como 2h cuando no tenia nada mejor que hacer)

void solve(){
  int N; cin >> N;

  vector<int> nums;
  bool n = false, p = false;
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    if (x == 0) continue;

    if (x > 0) p = true;  
    else if (x < 0) n = true;

    nums.push_back(abs(x));
  }
  N = nums.size();

  if (N==1){
    cout << "SI\n";
    return;
  }

  if (n && p){
    cout << "NO\n";
    return;
  }
  sort(nums.begin(), nums.end());

  int dif = nums[0];
  for (int i = 1; i<N; ++i){
    if (nums[i] - nums[i-1] != dif){
      cout << "NO\n";
      return;
    }
  }

  cout << "SI\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}

/*
MY OLD SOLUTION (65 pts.):
for (int i=N-1; i>=0; --i){
    int l = i-1, r = 0;
    while(l >= r){
      int act = nums[l] + nums[r];

      if (act != nums[i]){
        cout << "NO\n";
        return;
      }

      --l; ++r;
    }
  }
*/