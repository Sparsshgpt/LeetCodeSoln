
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> inDegree, outDegree;

        for (auto& pair : pairs) {
            int start = pair[0], end = pair[1];

            graph[start].push_back(end);
            outDegree[start]++;
            inDegree[end]++;
        }

        int startNode = pairs[0][0];

        for (auto& [node, degree] : outDegree) {
            if (degree - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        vector<vector<int>> result;
        stack<int> st;
        st.push(startNode);

        while (!st.empty()) {
            int node = st.top();

            if (!graph[node].empty()) {
                int next = graph[node].back();
                graph[node].pop_back();
                st.push(next);
            } 
            else {
                st.pop();

                if (!st.empty()) {
                    result.push_back({st.top(), node});
                }
            }
        }

        reverse(result.begin(), result.end());

        return result;
    }
};
