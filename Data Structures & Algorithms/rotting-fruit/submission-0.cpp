class Solution {
    struct MyState {
        int row;
        int column;
        int minutes;
    };
    struct MyComparator {
        bool operator()(const MyState& a, const MyState& b){
            return a.minutes > b.minutes;
        }
    };
public:
    bool isValid(int row, int column, int totalRows, int totalColumns) {
        return row >= 0 && column >= 0 && row < totalRows && column < totalColumns; 
    }
    int orangesRotting(vector<vector<int>>& grid) {
        std::priority_queue<MyState, std::vector<MyState>, MyComparator> pq;
        int totalRows = grid.size();
        int totalColumns = grid[0].size();
        int time = 0;
        std::vector<std::vector<bool>> visited(totalRows, std::vector<bool>(totalColumns, false));
        int freshFruits = 0;
        for(int i = 0; i < totalRows; i++) {
            for(int j = 0; j < totalColumns; j++) {
                if(grid[i][j] == 2){
                    pq.push(MyState{i, j, 0});
                    visited[i][j] = true;
                }
                if(grid[i][j] == 1){
                    freshFruits++;
                }
            }
        }
        
        std::vector<std::pair<int, int>> directions{{0, 1}, {-1, 0}, {0, -1}, {1, 0}};
        while(!pq.empty()){
            MyState current = pq.top();
            pq.pop();
            time = std::max(time, current.minutes);
            for(const auto&dir : directions) {
                int newRow = current.row + dir.first;
                int newColumn = current.column + dir.second;
                int newMinutes = current.minutes + 1;

                if(!isValid(newRow, newColumn, totalRows, totalColumns)) continue;
                if(!visited[newRow][newColumn] && grid[newRow][newColumn] == 1){
                    visited[newRow][newColumn] = true;
                    freshFruits--;
                    grid[newRow][newColumn] = 2;
                    pq.push({newRow, newColumn, newMinutes});
                }
            }
        }
        return freshFruits == 0 ? time : -1;
    }
};