#include <iostream>
#include <queue>
#include <string>

using namespace std;

class StackUsingQueues {
private:
    queue<int> q1, q2;

public:
    // Pushes element x onto the stack.
    void push(int x) {
        // Push new element to the empty q2
        q2.push(x);
        
        // Move all elements from q1 to q2
        while (!q1.empty()) {
            q2.push(q1.front());
            q1.pop();
        }
        
        // Swap names of q1 and q2 so q1 always contains the stack elements
        swap(q1, q2);
    }

    // Removes the element on top of the stack and returns that element.
    int pop() {
        int val = q1.front();
        q1.pop();
        return val;
    }

    // Get the top element.
    int top() {
        return q1.front();
    }

    // Returns whether the stack is empty.
    bool empty() {
        return q1.empty();
    }
};

