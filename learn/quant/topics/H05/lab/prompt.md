# Lab · Two nulls

1. Make 500 daily returns of pure noise. Define 20 rules: long if the sum of the last k returns is positive, for k from 1 to 20.
2. Pick the best by total return.
3. Null A: shuffle the returns 199 times and run only the winner.
4. Null B: shuffle 199 times and rerun all 20 rules, keeping the best each time.
5. Compare the two p-values. Say what exchangeability you assumed, and the smallest p you can report.
