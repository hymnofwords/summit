"""Counting: published types of question and a fresh one, each solved by formula and by listing everything."""
from itertools import combinations, product
from math import comb

deck = [(r, s) for r in range(13) for s in range(4)]
one_pair_formula = 13 * comb(4, 2) * comb(12, 3) * 4**3
print("poker hand with exactly one pair:", f"{one_pair_formula:,} of {comb(52, 5):,} = {one_pair_formula / comb(52, 5):.4f}")
small = [(r, s) for r in range(5) for s in range(4)]        # listing works for a small pack: 5 ranks, hands of 4
listed = sum(sorted([r for r, _ in h].count(k) for k in set(r for r, _ in h)) == [1, 1, 2] for h in combinations(small, 4))
print("small pack, 20 cards, hands of 4: formula", 5 * comb(4, 2) * comb(4, 2) * 4**2, "listing", listed)

print("\nfresh question: 8 shares from 3 sectors (4 banks, 3 miners, 1 airline); choose 4, at least one bank and at least one miner")
names = ["B"] * 4 + ["M"] * 3 + ["A"]
listed = sum("B" in h and "M" in h for h in combinations(names, 4))
print("  listing:", listed, "| total", comb(8, 4), "- no bank", comb(4, 4), "- no miner", comb(5, 4), "+ neither", 0, "=", comb(8, 4) - comb(4, 4) - comb(5, 4))
wrong = 4 * 3 * comb(6, 2)
print("  tempting: pick a bank, a miner, then any two:", wrong)
