class Solution {
public:
    void fn(int sum, int i, int target, std::vector<int>& solution, std::vector<int>& nums, std::vector<std::vector<int>>& answer){
        if(sum > target){
            return;
        }

        if(sum == target){
            answer.push_back(solution);
            return;
        }

        for(int j = i; j < nums.size(); j++){
            if (sum + nums[j] > target) {
                break; 
            }
            solution.push_back(nums[j]);
            fn(sum + nums[j], j, target, solution, nums, answer);
            solution.pop_back();
        }
    }
    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        std::vector<std::vector<int>> answer;
        std::vector<int> solution;
        
        std::sort(nums.begin(), nums.end());
        
        fn(0, 0, target, solution, nums, answer);
        return answer;
    }
};
