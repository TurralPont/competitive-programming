#include <iostream>

using namespace std;

int main(){
  int a, b, c; cin >> a >> b >> c;

  if (a < b) std::swap(a,b);
  if (a < c) std::swap(a, c);
  if (b < c) std::swap(b, c);

  if (a <= 20 && b <= 12 && c <= 4){
    cout << "A\n";
  } else if (a <= 40 && b <= 20 && c <= 10){
    cout << "B\n";
  } else if (a <= 80 && b <= 40 && c <= 40){
    cout << "C\n";
  } else if (a <= 150 && b <= 75 && c <= 60){
    cout << "D\n";
  } else {
    cout << "E\n";
  }

  return 0;
}