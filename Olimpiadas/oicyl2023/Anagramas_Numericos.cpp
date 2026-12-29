#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool isAnagram(string og, string comprobar){
  sort(comprobar.begin(), comprobar.end());
  return og == comprobar;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  string num; cin >> num;
  sort(num.begin(), num.end());

  int N; cin >> N;
  for (int i=0; i<N; ++i){
    string numCheck; cin >> numCheck;
    cout << (isAnagram(num, numCheck) ? "Anagrama\n" : "No\n");
  }
  return 0;
}