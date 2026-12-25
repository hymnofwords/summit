"""B05 reference lab: SQLite persistent records (instruments, orders, fills).

Demonstrates:
- PRAGMA foreign_keys = ON and CHECK constraints
- LEFT JOIN + COALESCE keeping unfilled orders visible
- EXPLAIN QUERY PLAN verifying index usage
- Atomic transaction rollback on interrupted import
- Idempotent retry without duplicate fills (and loud rejection on conflicts)

Run:
    python learn/quant/topics/B05/lab/ledger_sqlite.py
"""

from dataclasses import dataclass
import sqlite3


@dataclass(frozen=True)
class Fill:
    fill_id: str
    order_id: str
    qty: int
    price_ticks: int
    fee_ticks: int = 0


def init_db():
    conn = sqlite3.connect(":memory:", isolation_level=None)
    conn.execute("PRAGMA foreign_keys = ON;")
    conn.executescript("""
        CREATE TABLE instruments (
            symbol     TEXT PRIMARY KEY,
            tick_size  INTEGER NOT NULL CHECK (tick_size > 0),
            currency   TEXT NOT NULL
        );

        CREATE TABLE orders (
            order_id    TEXT PRIMARY KEY,
            symbol      TEXT NOT NULL REFERENCES instruments(symbol),
            side        TEXT NOT NULL CHECK (side IN ('BUY', 'SELL')),
            qty         INTEGER NOT NULL CHECK (qty > 0),
            limit_ticks INTEGER NOT NULL CHECK (limit_ticks > 0)
        );

        CREATE TABLE fills (
            fill_id     TEXT PRIMARY KEY,
            order_id    TEXT NOT NULL REFERENCES orders(order_id),
            qty         INTEGER NOT NULL CHECK (qty > 0),
            price_ticks INTEGER NOT NULL CHECK (price_ticks > 0),
            fee_ticks   INTEGER NOT NULL DEFAULT 0 CHECK (fee_ticks >= 0)
        );

        CREATE INDEX idx_fills_order_id ON fills(order_id);
    """)
    return conn


def import_fills_atomic(conn, fills, *, fail_at_id=None):
    conn.execute("BEGIN")
    try:
        for f in fills:
            if fail_at_id and f.fill_id == fail_at_id:
                raise RuntimeError(f"SIMULATED_INTERRUPT at {f.fill_id}")
            existing = conn.execute(
                "SELECT order_id, qty, price_ticks, fee_ticks FROM fills WHERE fill_id = ?",
                (f.fill_id,),
            ).fetchone()
            incoming = (f.order_id, f.qty, f.price_ticks, f.fee_ticks)
            if existing is None:
                conn.execute(
                    "INSERT INTO fills (fill_id, order_id, qty, price_ticks, fee_ticks) VALUES (?, ?, ?, ?, ?)",
                    (f.fill_id, *incoming),
                )
            elif existing == incoming:
                continue
            else:
                raise ValueError(f"CONFLICTING_FILL {f.fill_id}: db={existing}, got={incoming}")
        conn.execute("COMMIT")
    except Exception:
        conn.execute("ROLLBACK")
        raise


def open_quantities(conn):
    return conn.execute("""
        SELECT
            o.order_id,
            o.qty AS order_qty,
            COALESCE(SUM(f.qty), 0) AS filled_qty,
            o.qty - COALESCE(SUM(f.qty), 0) AS open_qty
        FROM orders o
        LEFT JOIN fills f ON f.order_id = o.order_id
        GROUP BY o.order_id, o.qty
        ORDER BY o.order_id
    """).fetchall()


def run_self_tests():
    conn = init_db()
    conn.execute("INSERT INTO instruments VALUES ('SIMA', 1, 'SIM')")
    conn.execute("INSERT INTO orders VALUES ('ORD-1', 'SIMA', 'BUY', 5, 700)")
    conn.execute("INSERT INTO orders VALUES ('ORD-2', 'SIMA', 'BUY', 4, 690)")

    # 1. Foreign key enforcement rejects orphan fill
    orphan_rejected = False
    try:
        import_fills_atomic(conn, [Fill("FX", "ORD-MISSING", 1, 700, 0)])
    except sqlite3.IntegrityError:
        orphan_rejected = True
    assert orphan_rejected, "PRAGMA foreign_keys must reject orphan fills"

    batch = [
        Fill("F1", "ORD-1", 2, 700, 10),
        Fill("F2", "ORD-1", 1, 695, 5),
    ]

    # 2. Interrupt import halfway through -> ROLLBACK leaves 0 fills
    interrupted = False
    try:
        import_fills_atomic(conn, batch, fail_at_id="F2")
    except RuntimeError:
        interrupted = True
    assert interrupted
    assert conn.execute("SELECT COUNT(*) FROM fills").fetchone()[0] == 0

    # 3. Retry cleanly -> 2 fills committed
    import_fills_atomic(conn, batch)
    assert conn.execute("SELECT COUNT(*) FROM fills").fetchone()[0] == 2

    # 4. Exact replay is idempotent -> STILL 2 fills
    import_fills_atomic(conn, batch)
    assert conn.execute("SELECT COUNT(*) FROM fills").fetchone()[0] == 2

    # 5. Conflicting duplicate rolls back loudly
    conflict_caught = False
    try:
        import_fills_atomic(conn, [Fill("F1", "ORD-1", 9, 700, 10)])
    except ValueError:
        conflict_caught = True
    assert conflict_caught
    assert conn.execute("SELECT qty FROM fills WHERE fill_id = 'F1'").fetchone()[0] == 2

    # 6. LEFT JOIN keeps unfilled ORD-2 visible with open_qty = 4
    rows = open_quantities(conn)
    assert rows == [
        ("ORD-1", 5, 3, 2),
        ("ORD-2", 4, 0, 4),
    ], f"unexpected open quantities: {rows}"

    # 7. Verify index is used in query plan
    plan = conn.execute("EXPLAIN QUERY PLAN SELECT * FROM fills WHERE order_id = 'ORD-1'").fetchall()
    plan_text = " ".join(str(r[-1]) for r in plan)
    assert "idx_fills_order_id" in plan_text, f"expected index usage, got: {plan_text}"

    conn.close()
    print("B05 ledger_sqlite.py PASS · LEFT JOIN, rollback, idempotent retry & index verified")
    print("open_quantities:", rows)


def worksheet():
    """The orders and import batches from the lab instructions."""
    conn = init_db()
    conn.execute("INSERT INTO instruments VALUES ('SIMA', 1, 'SIM')")
    for row in [("P-1", "BUY", 8, 412), ("P-2", "SELL", 5, 415), ("P-3", "BUY", 6, 409), ("P-4", "BUY", 3, 408)]:
        conn.execute("INSERT INTO orders VALUES (?, 'SIMA', ?, ?, ?)", row)

    batch1 = [Fill("F1", "P-1", 3, 410, 5), Fill("F2", "P-2", 5, 415, 5), Fill("F3", "P-1", 2, 411, 5)]
    batch2 = [Fill("F4", "P-3", 4, 409, 5), Fill("F5", "P-9", 1, 409, 5)]
    batch2_fixed = [batch2[0], Fill("F5", "P-1", 1, 409, 5)]
    batch3 = [Fill("F6", "P-4", 3, 408, 5), Fill("F2", "P-2", 5, 416, 5)]

    print("\nworksheet, open quantity per order")
    stages = [("batch 1", batch1), ("batch 2", batch2), ("batch 2 corrected", batch2_fixed),
              ("batch 2 corrected again", batch2_fixed), ("batch 3", batch3)]
    for name, batch in stages:
        try:
            import_fills_atomic(conn, batch)
            result = "committed"
        except (ValueError, sqlite3.IntegrityError) as err:
            result = f"rolled back ({err})"
        rows = conn.execute("SELECT COUNT(*) FROM fills").fetchone()[0]
        print(f"  {name}: {result}; {rows} rows; open", {r[0]: r[3] for r in open_quantities(conn)})

    inner = conn.execute("SELECT DISTINCT o.order_id FROM orders o JOIN fills f ON f.order_id = o.order_id ORDER BY 1").fetchall()
    print("  INNER JOIN lists only:", [r[0] for r in inner])
    for f in batch3:
        conn.execute("INSERT OR IGNORE INTO fills VALUES (?, ?, ?, ?, ?)", (f.fill_id, f.order_id, f.qty, f.price_ticks, f.fee_ticks))
    print("  batch 3 with INSERT OR IGNORE:", conn.execute("SELECT COUNT(*) FROM fills").fetchone()[0], "rows; F2 price in table",
          conn.execute("SELECT price_ticks FROM fills WHERE fill_id = 'F2'").fetchone()[0])
    conn.close()


if __name__ == "__main__":
    run_self_tests()
    worksheet()
