# Lab · The order ticket

Build `ticket.py` yourself. Try not to copy it from lesson 3.

It must ask for a **quantity** (whole number) and a **price**, then print `Order value: ` followed by quantity times price with two decimals.

1. Before writing code, work out by hand the value of 15 shares at 8.40.
2. Write the script, save it, and run it in a terminal with 15 and 8.40.
3. Run it again from the start with 25 and 8.40. Predict first. Do not edit the file between the runs.
4. Remove the two conversion lines, pass the text straight to the multiplication, and run. Read the last line of the traceback and explain it in your own words.
5. Now use `quantity_text + price_text` in place of the multiplication and print the result. Say why there is no error.
6. Restore the program. Put `breakpoint()` before the multiplication and print the type of `quantity` and of `price`.

Save the working file. It is your first reusable tool.
