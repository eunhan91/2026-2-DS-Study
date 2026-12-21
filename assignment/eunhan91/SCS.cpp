/*
1. 사용한 AI: GPT-6.3 Astra(High)
2. 과제에 활용한 부분: 교수님 주석 해석, identifier 결정, 순회범위 결정
3. 어떤 도움이 필요했는지: 교수님이 말씀하신 적절한 추가값이 있으면 순회를 줄일 수 있다는 내용에 대하여 질문하였고
사전에 열의 합과 행의 합을 결정하면, 탐색 범위를 줄일 수 있다는 것을 깨달았습니다. 이후 순회를 돌릴 때, 계속 순회 범위
작성을 잘못하는 로직에러 해결과 적절한 식별자 결정에 도움 받았습니다.
4. AI 제시 코드에서 추가, 개선한 부분: 해당사항 없음

**가을 학기 한 학기동안 많은 것을 배웠습니다! 도움주신 교수님, 그리고 조교님 정말 감사했습니다!!
다시 뵐 수 있다면 봄 학기 알고리즘 강의에서 뵙겠습니다!!
*/
#include <bits/stdc++.h>

using namespace std;

struct cell{
    char value;
    int row_sum;
    int col_sum;
};

void get_values(int& k, string& SCS, int& U, vector<vector<cell>>& grid){
    cin >> k >> SCS;
    cin >> U;

    grid.resize(U+1, vector<cell>(U+1));

    string line;

    for(int i = 1; i <= U; ++i){
        cin >> line;

        for(int j = 1; j <= U; ++j){
            cell& cur = grid[i][j];

            cur.value = line[j-1];

            int bit = cur.value - '0';

            cur.row_sum = grid[i][j-1].row_sum + bit;
            cur.col_sum = grid[i-1][j].col_sum + bit;
        }
    }
}

int count_occurrences(const string& SCS, const vector<vector<cell>>& grid, int k){
    string str = SCS + SCS;
    string candidate(SCS.size(), '0');

    int U = grid.size() - 1;
    int target = count(SCS.begin(), SCS.end(), '1');
    int cnt = 0;
    int d = k - 1;

    for(int i = 1; i <= U-d; ++i){
        for(int j = 1; j <= U-d; ++j){
            int bottom = i + d;
            int right = j + d;

            int sum = grid[i][right].row_sum - grid[i][j-1].row_sum
                    + grid[bottom][right].row_sum - grid[bottom][j-1].row_sum
                    + grid[bottom-1][j].col_sum - grid[i][j].col_sum
                    + grid[bottom-1][right].col_sum - grid[i][right].col_sum;

            if(sum != target)
                continue;

            for(int t = 0; t < d; ++t){
                candidate[t]     = grid[i][j+t].value;
                candidate[d+t]   = grid[i+t][right].value;
                candidate[2*d+t] = grid[bottom][right-t].value;
                candidate[3*d+t] = grid[bottom-t][j].value;
            }

            if(str.find(candidate) != string::npos)
                ++cnt;
        }
    }

    return cnt;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, U, cnt;
    string SCS;
    vector<vector<cell>> grid;

    get_values(k, SCS, U, grid);

    cnt = count_occurrences(SCS, grid, k);

    cout << cnt;
}