/*
1. 사용한 AI (model 까지) :
    Chat GPT 6 Astra

2. 과제에서 활용한 부분 :
    함수 구현에 있어서 활용을 하였습니다.

3. 어떤 도움이 필요했는지 :
    dijkstra에서 시작 정점이 아닌 순간부터는 교차로 비용을 포함시켜야하는 것을 알 수 있었습니다.

4. AI 제시 코드에서 추가, 개선한 부분 :
    기존 dijkstra에서 교차로 정점을 더하는 것을 포함시켰습니다.
*/

#include <bits/stdc++.h>
using namespace std;

#define INF 1e9

vector<int> adj[26];
int n, u, v;  // 도로 하나의 이동 시간, 교차로 차수당 통과 시간
char a, b, c;

void input(){
    cin >> n >> u >> v;
    cin >> a >> b >> c;

    for (int i = 0; i < n; i++) {
        char cur, next;
        cin >> cur;
        while (cin >> next && next != '$') {
            adj[cur - 'a'].push_back(next - 'a');
        }
    }
}

vector<int> dijkstra(int start) {
    vector<int> dist(26, INF);
    using State = pair<int, int>;  // {도착 시간, 현재 정점}
    priority_queue<State, vector<State>, greater<State>> pq;

    dist[start] = 0;
    pq.emplace(0, start);

    while (!pq.empty()) {
        auto [time, cur] = pq.top();
        pq.pop();

        if (time != dist[cur]) continue;

        // 현재 정점을 떠날 때 교차로 비용을 더한다. 출발점에서는 0이다.
        int degree = static_cast<int>(adj[cur].size());
        int cross = (cur == start) ? 0 : degree * v;
        int nextTime = time + cross + u;

        for (int next : adj[cur]) {
            if (nextTime < dist[next]) {
                dist[next] = nextTime;
                pq.emplace(nextTime, next);
            }
        }
    }
    return dist;
}

pair<char, int> prepro(){
    auto da = dijkstra(a - 'a');
    auto db = dijkstra(b - 'a');
    auto dc = dijkstra(c - 'a');

    char place = '@';
    int best = INF;

    for (int x = 0; x < 26; ++x) {
        int meet = max({da[x], db[x], dc[x]});
        if (meet < best) {
            best = meet;
            place = static_cast<char>('a' + x);
        }
    }
    return {place, best};
}

void output(char place, int best){
    cout << place << '\n';
    cout << (best == INF ? -1 : best) << '\n';
}

int main() {
    input();
    auto [place, best] = prepro();
    output(place, best);
}
