#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

#define pi pair<int,int>

// 2l + b > B -> B - b < l + l
// B > b

void solve(){
  int N; cin >> N;

  vector<int> arr(N);
  for (int & x : arr) cin >> x;
  sort(arr.begin(), arr.end());

  int a;
  int A=-1;
  for (int i=1; i<N; ++i){
    pi act(arr[i-1], arr[i]);

    if (arr[i-1]  == arr[i]){
      if (A == -1){
        a = arr[i];
        A = i-1;
        break;
      }
    }
  }

  if (A == -1){
    cout << "-1\n";
    return;
  }

  pi mn(0, 1e9);
  int mnDelta = 1e9;
  for (int i=1; i<N; ++i){
    if (i == A || i == A+1 || i == A+2){
      continue;
    } 

    if (mnDelta < a + a){
      break;
    }

    pi act(arr[i-1], arr[i]);
    int delta = arr[i] - arr[i-1];

    if (delta < mnDelta){
      mn = act;
      mnDelta = delta;
    }
  }

  if (A-1 >= 0 && A+2 < N && (arr[A+2] - arr[A-1] < mnDelta)){
    mn = pi(arr[A+2], arr[A-1]);
    mnDelta = arr[A+2] - arr[A-1];
  }

  if (mnDelta >= a + a){
    cout << "-1\n";
    return;
  }

  cout << a << ' ' << a << ' ' << mn.first << ' ' << mn.second << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}