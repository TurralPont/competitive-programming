#include <iostream>
#include <vector>

using namespace std;

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int N; cin >> N;

  vector<vector<int> > nums(N, vector<int>(N, 0));
  int count = 1;
  for (int i=0; i<N; ++i){
    for (int j=0; j<i; ++j){
      nums[j][i] = count;
      ++count;
    }
  }

  for (int i=0; i<N-1; ++i){
    cout << nums[i][i+1];
    for (int j=i+2; j<N; ++j){
      if (nums[i][j]!=0){
        cout << ' ' << nums[i][j];
      }
    }
    cout << '\n';
  }

  return 0;
}