#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;
vector <vector<int>> adj;
const int UNMATCHED = 0;
const int INSTALLED = 1;
const int WATCHED = 2;

int dfs(int here, vector<bool>& visited, int &answer){
    visited[here]=true;
    int childState[3]={0,0,0};
    for(int next: adj[here]){
        if(!visited[next]){
            int state = dfs(next, visited, answer);
            childState[state]++;

        }
    }
    if (childState[UNMATCHED]>0){
        answer++;
        return INSTALLED;
    }
    if(childState[INSTALLED]>0)return WATCHED;
    return UNMATCHED;

}
int solve(int G) {
	int answer = 0;
	// TO DO //
    vector<bool> visited(G, false);
    for(int i=0;i<G;i++){
        if(!visited[i]){
            int state = dfs(i, visited, answer);
            if(state == UNMATCHED)answer++;

        }
    }

	return answer;
}

int main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int C, H, G, p1, p2;
	cin >> C;

	while (C--) {
		cin >> G >> H;
		adj = vector<vector<int>>(G);

		for (int i = 0; i < H; i++) {
			cin >> p1 >> p2;

			adj[p1].push_back(p2);
			adj[p2].push_back(p1);
		}

		cout << solve(G) << endl;
	}

	return 0;
}
