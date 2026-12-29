#include <iostream>
#include <string>

using namespace std;

int main(){
  int N; cin >> N;

  int total=0;
  while(N--){
    string str; cin >> str;
    total+=str.size();
  }

  cout << total << '\n';
  return 0;
}