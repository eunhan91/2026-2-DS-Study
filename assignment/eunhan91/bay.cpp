/*
1. 사용한 AI: GPT-6.2 Astra(High)
2. 과제에 활용한 부분: find_bay_edge의 작성, identifier 결정
3. 어떤 도움이 필요했는지: 넓이를 구하는 아이디어가 떠오르지 않았습니다. dfs로 traversal 하는 부분까지 구현한 후, 어떻게 넓이를 구할지 의견을 구하여
코드 작성에 사용하였습니다. 외에도 이차원 백터를 입력 편의성을 위해 일차원으로 구현함에 따라 나누어야 했던, 행의 크기를 잘못 구현한 점에 대한 도움을
받았습니다.
4. AI 제시 코드에서 추가, 개선한 부분: 쓸데없이 더 사용한 변수 부분들을 삭제하였습니다. 
*/
#include <bits/stdc++.h>

using namespace std;
using lattice_vector = vector<array<bool, 2>>;
using ipair = pair<int, int>;

void make_lattice(lattice_vector & lattice, int & n, int & area){
    cin >> n >> area;
    lattice.resize(n*n + 1);

    for(int i = 0; i < n*n - 1; ++i){
        int lower_id, higher_id;
        cin >> lower_id >> higher_id;

        if(higher_id - lower_id == 1) lattice[lower_id][0] = true;
        else                          lattice[lower_id][1] = true;
    }
}

ipair find_bay_edge(const lattice_vector & lattice, int n, int area){
    vector<int> sum(n*n + 1);
    vector<bool> visited(n*n + 1);
    stack<int> pending;
    pending.push(1);
    visited[1] = true;

    while(!pending.empty()){
        int u = pending.top();
        pending.pop();

        int col = (u - 1) % n + 1; 

        auto visit = [&](int v, int weight){
            if(visited[v]) return;
            visited[v] = true;
            sum[v] = sum[u] + weight;
            pending.push(v);
        };

        if(lattice[u][0])              visit(u + 1, 0);
        if(lattice[u][1])              visit(u + n, col);
        if(col > 1 && lattice[u-1][0]) visit(u - 1, 0);
        if(u > n && lattice[u-n][1])   visit(u - n, -col);
    }

    for(int u = 1; u <= n*n; ++u){
        int col = (u - 1) % n + 1;
        if(col < n && !lattice[u][0] && abs(sum[u+1] - sum[u]) == area) return {u, u + 1};
        if(u + n <= n*n && !lattice[u][1] && abs(sum[u+n] - sum[u] - col) == area) return {u, u + n};
    }
    return {0, 0};
}

void print_result(ipair result){
    cout << result.first << ' ' << result.second << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    lattice_vector lattice;
    int area, n;
    make_lattice(lattice, n, area);
    ipair result = find_bay_edge(lattice, n, area);
    print_result(result);
}
