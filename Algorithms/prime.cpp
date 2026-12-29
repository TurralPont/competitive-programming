#include <iostream>

using namespace std;

#define ll long long int

int main(){
  ll N; cin >> N;

  if (N%2 == 0){
    cout << "SI\n";
    return 0;
  } 

  for (ll i=3; i*i<=N; i+=2){
    if (N % i == 0){
      cout << "NO: " << i << '\n';
      return 0;
    }
  }

  cout << "SI\n";
}