#include <bits/stdc++.h>
using namespace std;

struct casilla{
  int lados[4];                  //N, E, S, O,     -1 = Unknown / 0 = Free / 1 = Wall
  bool visit = false;
};
using vv = vector<vector<casilla>>;

void dfs(pair<int, int> node, vv& lab, int lnode){
  lab[node.first][node.second].visit = true;

  for(auto& x : lab[node.first][node.second].lados){
    if(!lab[x.first][x.second].visit){
      dfs(x, lab, node);
    }
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vv lab;
  
  return 0;
}
