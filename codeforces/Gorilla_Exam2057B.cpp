#include <iostream>
#include <set>
#include <algorithm>
#include <map>
#include <vector>

using namespace std;

void solve(){
  int N, K; cin >> N >> K;
  set<int> nums;
  map<int,int> times; 

  for (int i=0; i<N; ++i){
    int num; cin >> num;
    nums.insert(num);
    times[num] = (times.count(num) ? times[num]+1 : 1);
  }

  int total = nums.size();
  vector<int> todos;

  for (set<int>::iterator it = nums.begin(); it != nums.end(); ++it){
    todos.push_back(times[*it]);
  }
  sort(todos.begin(), todos.end());

  for (int i=0; i<todos.size(); ++i){
    if (K >= todos[i]){
      total--;
      K -= todos[i];
    } else {
      break;
    }
  }

  cout << max(1, total) << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}