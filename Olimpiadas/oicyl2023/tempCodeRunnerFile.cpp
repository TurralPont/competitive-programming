#include <iostream>

using namespace std;

bool isSpy(int num){
  int product=1, sum=0;
  while(num > 0){
    int digit = num%10;
    product *= digit;
    sum += digit;

    num /= 10;
  }

  return product == sum;
}

void solve(){
  int num; cin >> num;
  cout << (int)isSpy(num) << '\n';
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}