#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int main()
{
  int t;
  cin >> t;
  while(t--){
  vector<int> par;
  vector<int> impar;
  int n, m, x;
  cin >> n >> m;
  for (int i = 0; i < n * m; i++)
  {
    cin >> x;

    if (x % 2 == 0)
    {
      par.push_back(x);
    }
    else
    {
      impar.push_back(x);
    }
  }
  
  int dif = par.size()-impar.size();
  if (abs(dif) >= 2){
    cout << -1 << endl;
  } else {
    int mod = (par.size()>=impar.size())? 0 : 1;
    for (int i = mod; i < n+mod; i++)
    {
      int firstEven = i%2;
      for (int j = 0; j < m; j++)
      {
        if (j%2 == firstEven){
          cout << par.back() << ' ';
          par.pop_back();
        } else {
          cout << impar.back() << ' ';
          impar.pop_back();
        }
      }
      cout << "\n";
    }
  }
  }
  return 0;
}