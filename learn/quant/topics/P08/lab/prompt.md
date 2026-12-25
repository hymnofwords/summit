# Lab · Predicting is not earning

Each case has imbalance I, uniform from -1 to 1. The next mid move is one tick: up with probability 0.5 + 0.35 x I. You post a buy at the bid, half a tick below the mid. If the price then falls you are filled. If it rises you are filled with probability 0.2.

1. Predict the value of the order at I = 0.6, ignoring fills and then given a fill.
2. Simulate 200,000 cases. Report both values in bands of I.
3. Is there any band where posting pays?
4. In a later period the slope drops from 0.35 to 0.10. Recompute, using your old model to choose when to post.
5. Add a feature that uses a message arriving after the decision, note the jump in accuracy, then remove it and explain.
