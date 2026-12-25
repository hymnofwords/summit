# Lab · Break-even machine

Buy at 10.00, sell at 10.50, cost 0.10 per unit, flat fee 6, lot size 10.

1. Write `profit(q)`. Make it reject a negative size and a size that is not a whole lot. No trade must give 0.
2. Before running it, predict the first lot size that makes money.
3. Print profit and cost per unit for every lot from 0 to 250. Handle zero openly.
4. Add the impact cost 0.002 x q per unit. Find the best lot size.
5. Change the fee to 25 and explain what you see.
