class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int max = *std::max_element(piles.begin(), piles.end());
        int low = 1;
        int high = max;

        while(low < high) {
            int mid = (low + high) / 2;
            long long sumOfHours = 0;
            for(int i = 0; i < piles.size(); i++){
                sumOfHours += (static_cast<long long>(piles[i]) + mid - 1) / mid;

            }

            if(sumOfHours > h) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        return high;
    }
};
