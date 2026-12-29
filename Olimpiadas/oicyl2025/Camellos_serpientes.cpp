#include <iostream>
#include <string>

using namespace std;

int main(){
  string var; cin >> var;

  for (char c : var){
    if (c >= 'a'){
      cout << c;
    } else {
      cout << '_' << (char)('a' + (c-'A')); 
    }
  }
  cout << '\n';
}