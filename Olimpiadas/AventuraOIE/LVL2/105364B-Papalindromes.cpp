#include <iostream>
#include <vector>
#include <set>

using namespace std;

#define vi vector<int>
#define vii vector<vi>

bool isPalindrome(int n){
  int x=n; 
  vector<int> digits;
  while(x>0){
    digits.push_back(x%10);
    x/=10;
  }

  for (int i=0; i<digits.size()/2; ++i){
    if (digits[i] != digits[digits.size()-i-1]){
      return false;
    }
  }

  return true;
}

int nextNum(int n){
  int reversed=0;
  int x=n; 

  while(x>0){
    reversed = reversed*10 + x%10;
    x/=10;
  }

  return (n + reversed) / 2;
}

void solve(){
  int N; cin >> N;
  set<int> done; 
  
  while(!isPalindrome(N)){
    if (done.count(N)){
      cout << "Que complicado!\n";
      return;
    }
    done.insert(N);
    N = nextNum(N);
  }

  cout << N << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}