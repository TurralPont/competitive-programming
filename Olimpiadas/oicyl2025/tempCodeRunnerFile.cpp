#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main(){
  set<vector<int> > pachi;

  for (int i=8; i>2;--i){
    vector<int> vec;
    for (int j=0; j<i; ++j){
      vec.push_back(j);
    }
    pachi.insert(vec);
  }

  for (vector<int> v : pachi){
    for (int n : v){
      cout << n << ' ';
    }
    cout << '\n';
  }
  return 0;
}
