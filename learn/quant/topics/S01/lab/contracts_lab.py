"""S01 lab: move old fill records to a new version without changing the money.

Standard library only. Run from the Summit folder:
    python learn/quant/topics/S01/lab/contracts_lab.py
"""

import json
from decimal import Decimal

FILL_V1 = {"version", "fill_id", "instrument_id", "side", "qty", "price_ticks", "fee_ticks"}
FILL_V2 = FILL_V1 | {"fee_currency", "notes"}
INSTRUMENT = {"version", "instrument_id", "ticker", "currency", "contract_size", "valid_from"}
QUOTE = {"version", "instrument_id", "event_time", "received_time", "bid_ticks", "bid_qty", "ask_ticks", "ask_qty"}
TICK = {1: Decimal("0.01"), 2: Decimal("0.0001")}


class SetAside(Exception):
    """The record is kept for a person to look at. It is not booked and not deleted."""


def check(rec, allowed, required, whole, ids):
    unknown = set(rec) - allowed
    if unknown:
        raise SetAside(f"unknown field {sorted(unknown)}")
    missing = required - set(rec)
    if missing:
        raise SetAside(f"missing field {sorted(missing)}")
    for key in ids:
        if not isinstance(rec[key], str) or not rec[key]:
            raise SetAside(f"{key} is not text")
    for key in whole:
        if type(rec[key]) is not int:
            raise SetAside(f"{key} is not a whole number")
    return rec


def read_fill(text):
    """Read a version 1 or version 2 fill and return version 2."""
    rec = json.loads(text)
    version = rec.get("version")
    if version not in (1, 2):
        raise SetAside(f"unknown version {version}")
    allowed = FILL_V1 if version == 1 else FILL_V2
    check(rec, allowed, allowed - {"notes"}, ("qty", "price_ticks", "fee_ticks"), ("fill_id", "instrument_id"))
    if rec["side"] not in ("BUY", "SELL") or rec["qty"] <= 0:
        raise SetAside("side or quantity makes no sense")
    if version == 1:
        rec = {**rec, "version": 2, "price_ticks": rec["price_ticks"] * 100, "fee_ticks": rec["fee_ticks"] * 100,
               "fee_currency": "USD"}
    return rec


def read_instrument(text):
    return check(json.loads(text), INSTRUMENT, INSTRUMENT, ("contract_size",), ("instrument_id", "ticker", "currency", "valid_from"))


def read_quote(text):
    whole = ("bid_ticks", "bid_qty", "ask_ticks", "ask_qty")
    rec = check(json.loads(text), QUOTE, QUOTE, whole, ("instrument_id", "event_time", "received_time"))
    if rec["bid_ticks"] >= rec["ask_ticks"]:
        raise SetAside("bid is not below ask")
    return rec


def money(rec):
    return rec["qty"] * rec["price_ticks"] * TICK[rec["version"]]


def fill(version, fill_id, instrument, side, qty, price, fee, **extra):
    return json.dumps({"version": version, "fill_id": fill_id, "instrument_id": instrument, "side": side,
                       "qty": qty, "price_ticks": price, "fee_ticks": fee, **extra})


SHEET = [
    fill(1, "9007199254740992", "INS-7", "SELL", 100, 4130, 50),
    fill(1, "9007199254740993", "INS-7", "BUY", 300, 4125, 150),
    fill(1, "9007199254740995", "INS-9", "BUY", 40, 1999, 20),
    fill(2, "9007199254740997", "INS-9", "SELL", 10, 200550, 500, fee_currency="USD", notes={"desk": "paper"}),
    fill(1, "9007199254740999", "INS-7", "BUY", 200, 4127, 100, rebate_ticks=25),
    fill(1, "9007199254741001", "INS-9", "BUY", 60, 20.01, 30),
]


def main():
    ids = [json.loads(t)["fill_id"] for t in SHEET[:3]]
    as_decimals = [int(float(i)) for i in ids]
    print("first three IDs read as ordinary numbers:", as_decimals, "| different IDs left:", len(set(as_decimals)))

    good, aside = [], []
    for text in SHEET:
        try:
            good.append((json.loads(text), read_fill(text)))
        except SetAside as why:
            aside.append((json.loads(text)["fill_id"], str(why)))
    for old, new in good:
        # Reading the result again must change nothing, and the ID must survive the trip as text.
        assert read_fill(json.dumps(new)) == new and new["fill_id"] == old["fill_id"]
        assert money(old) == money(new)
        print(f"  {new['fill_id']}: price {old['price_ticks']} -> {new['price_ticks']}, money {money(new):.2f}")
    for fill_id, why in aside:
        print(f"  {fill_id}: set aside, {why}")

    # Separate check: the same totals from prices written as ordinary decimal text.
    by_hand = 100 * Decimal("41.30") + 300 * Decimal("41.25") + 40 * Decimal("19.99") + 10 * Decimal("20.055")
    assert by_hand == sum(money(n) for _, n in good)
    print(f"kept: {len(good)} records, {sum(n['qty'] for _, n in good)} shares, money {by_hand:.2f}")
    print("a second conversion without a version check:", 4125 * 100 * 100, "ticks, a price of", f"{4125 * 100 * 100 * TICK[2]:,.2f}")
    print(f"rebate missed if the unknown field is ignored: {25 * TICK[1]}")

    # The other two record types pass, and a broken one of each does not.
    ins = {"version": 1, "instrument_id": "INS-7", "ticker": "AAA", "currency": "USD", "contract_size": 1, "valid_from": "2024-01-02"}
    quo = {"version": 1, "instrument_id": "INS-7", "event_time": "2024-03-05T10:00:00.120Z",
           "received_time": "2024-03-05T10:00:00.135Z", "bid_ticks": 412400, "bid_qty": 300, "ask_ticks": 412600, "ask_qty": 200}
    read_instrument(json.dumps(ins))
    read_quote(json.dumps(quo))
    for reader, bad in ((read_instrument, {**ins, "price_step": 1}), (read_quote, {**quo, "bid_ticks": 412700})):
        try:
            reader(json.dumps(bad))
            raise AssertionError("a bad record was accepted")
        except SetAside:
            pass
    print("instrument and quote records: good ones read, bad ones set aside")
    print("S01 contracts_lab.py PASS")


if __name__ == "__main__":
    main()
