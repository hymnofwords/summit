# Lab · Rate curve and triangle

1. Represent the step rate curve as a list of (start, end, rate). Reject gaps, overlaps and reversed intervals.
2. Integrate it exactly, then with the midpoint rule on each piece.
3. Code the triangular density. Confirm its area is 1 and its mean is 5/3, by formula and numerically.
4. Integrate the triangle without splitting at 1, using 3 and then 6 slices. Compare the errors with the split version.
5. Break the input on purpose: delete the middle interval. Your code must refuse.
