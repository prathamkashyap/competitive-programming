/*
-------------------------------------------------------
Problem 901. Online Stock Span

Approach : Monotonic Stack
Pattern  : Stack, Previous Greater Element

Time      : O(1) amortized per next()
Aux Space : O(n)
Output    : O(1)

Key Insight:
Maintain a decreasing monotonic stack of:

    {price, span}

For the current price:
- Start span = 1 for today.
- Pop all previous prices <= current price.
- Add their stored spans to the current span.
- Push the current price with its total span.

Each price is pushed once and popped at most once,
so the amortized time per call is O(1).

-------------------------------------------------------
*/

class StockSpanner {
public:
    stack<pair<int, int>> st;

    StockSpanner() {
    }

    int next(int price) {
        int span = 1;

        while (!st.empty() && st.top().first <= price) {
            span += st.top().second;
            st.pop();
        }

        st.push({price, span});

        return span;
    }
};

/**
 * Your StockSpanner object will be instantiated and called as such:
 * StockSpanner* obj = new StockSpanner();
 * int param_1 = obj->next(price);
 */