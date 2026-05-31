vector<int> next_higher_peak(vector<int>& heights) {
    int n = heights.size();
    vector<int> result(n, -1);
    stack<int> st;

    for (int i = 0; i < n; ++i) {
        // While the current height is greater than the height 
        // at the index stored at the top of the stack
        while (!st.empty() && heights[i] > heights[st.top()]) {
            int index = st.top();
            st.pop();
            result[index] = heights[i];
        }
        // Push the current index onto the stack
        st.push(i);
    }

    return result;
}
