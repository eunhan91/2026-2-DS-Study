/*
1. 사용한 AI: GPT-6.2 Astra (High)

2. 과제에 활용한 부분: 다익스트라 알고리즘 구현 및 디버깅, 식별자 선정

3. 어떤 도움이 필요했는지: 확정한 정점을 visited에 표시하는 과정에서 정점 번호와
   벡터의 인덱스를 혼동한 부분을 점검하는 데 도움을 받았습니다. 또한 distance를
   갱신할 때 출발점과 중간 교차로의 통과 시간을 구분하도록 계산식을 수정하였습니다.
   변수의 역할이 잘 드러나는 식별자를 정할 때도 AI를 활용하였습니다.

4. AI 제시 코드에서 추가, 개선한 부분: 정점 문자를 인덱스로 변환하는 반복 표현을
   ASCIITOINT 매크로로 묶어 토큰 수를 줄였습니다. 다익스트라 구현은 AI가 제시한
   우선순위 큐 방식과 비교한 뒤, 제가 작성한 선형 탐색 방식을 유지하였습니다.
   정점이 최대 26개여서 후보 전체를 확인하는 비용이 작고, 더 짧은 경로를 발견해도
   같은 정점을 후보에 다시 넣을 필요 없이 distance만 갱신하면 되기 때문입니다.
*/

#include <bits/stdc++.h>

#define ASCIITOINT(x) (static_cast<int>(x) - 97)

using namespace std;
using adj_list = vector<vector<char>>;

int n_vortex, weight_vortex, weight_edge;

void read_input(adj_list & bar, vector<char> & start_vortexs) {
    cin >> n_vortex >> weight_edge >> weight_vortex;

    for (char & elem : start_vortexs)
        cin >> elem;

    while (n_vortex--) {
        char parent;
        cin >> parent;

        for (;;) {
            char child;
            cin >> child;

            if (child == '$') break;

            bar[static_cast<int>(parent) - 97].push_back(child);
        }
    }
}

vector<int> Dijkstras(const adj_list & bar, char start_vortex) {
    vector<int> distance(26, INT_MAX);
    vector<int> candidates;

    int target = ASCIITOINT(start_vortex);

    for (size_t i = 0; i < bar.size(); ++i)
        if (!bar[i].empty()) candidates.push_back(i);

    distance[target] = 0;

    for (;;) {
        int best = -1;
        int shortest = INT_MAX;

        for (size_t i = 0; i < candidates.size(); ++i) {
            int vertex = candidates[i];

            if (vertex == -1) continue; // 이미 방문한 노드

            if (distance[vertex] < shortest) {
                shortest = distance[vertex];
                best = i;
            }
        }

        if (best == -1) break;

        target = candidates[best];
        candidates[best] = -1;

        int degree = (target == ASCIITOINT(start_vortex))
                   ? 0
                   : static_cast<int>(bar[target].size());

        for (char dest : bar[target]) {
            int next = ASCIITOINT(dest);
            distance[next] = min(distance[next], shortest + degree * weight_vortex + weight_edge);
        }
    }

    return distance;
}

vector<vector<int>> calculate_distances(const adj_list & bar, const vector<char> & start_vortexs) {
    vector<vector<int>> result;

    for (const char & elem : start_vortexs)
        result.push_back(Dijkstras(bar, elem));

    return result;
}

void print_result(const vector<vector<int>> & result) {
    char meeting_place = '@';
    int best_time = INT_MAX;

    for (int i = 0; i < 26; ++i) {
        int meet_time = max({result[0][i], result[1][i], result[2][i]});

        if (meet_time < best_time) {
            best_time = meet_time;
            meeting_place = static_cast<char>('a' + i);
        }
    }

    cout << meeting_place << '\n';
    cout << (best_time == INT_MAX ? -1 : best_time) << '\n';
}

int main() {
    vector<char> start_vortexs(3);
    adj_list bar(26);

    read_input(bar, start_vortexs);
    vector<vector<int>> result = calculate_distances(bar, start_vortexs);
    print_result(result);
}