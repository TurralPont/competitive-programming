#include <iostream>
#include <vector>
#include <string>

using namespace std; // bad made

int piFunc(string palabra, vector <int> failList, int pos){
  if (pos == 0) return 0;
  if (palabra[failList.back()]==palabra[pos]){
    return failList.back()+1;
  } else
  {
    return 0;
  }
}
//bacbababaabcbab
int main(){
  string texto, palabra;
  getline(cin, texto);
  getline(cin, palabra);
  vector<int> failList;
  for (int i = 0; palabra.size() > failList.size();i++){
    failList.push_back(piFunc(palabra, failList, i));
  }

  return 0;
}