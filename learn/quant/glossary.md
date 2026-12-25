# Summit Quant Trading · Glossary

Units, symbols, market terms and first-definition owners. All monetary amounts in core exercises use minor units (e.g. cents / pence as integers) unless explicitly marked as decimal display units.

| Term | Symbol / Unit | Definition | First owner |
|---|---|---|---|
| Asset | units (integer shares/lots) | Something you own outright whose value depends on what someone will pay for it later, appearing only on the owner's asset side. | QT-A01.02 |
| Buying power | cash (minor units) | Unreserved cash available to back a new buy order. Reserving buying power stops accidental double-spending but does not transfer ownership. | QT-A01.01 |
| Broker (agent) | — | Intermediary that transmits orders and matches counterparties for a fee without taking the other side of the trade. | QT-A01.03 |
| Cancellation | event | Confirmed removal of the unfilled remainder of a working order. Releases reserved buying power; leaves already-filled units untouched. | QT-A01.04 |
| Cash | $C$ (minor units) | Money held directly by a party. Changes only on a confirmed fill, settlement, dividend, fee, or external flow — never on order submission. | QT-A01.01 |
| Contract | lots (integer) | A mutual promise to exchange cash or assets under stated terms. One party's asset is the counterparty's matching liability. | QT-A01.02 |
| Dealer (principal) | — | Intermediary that buys and sells from its own inventory, taking price and inventory risk to provide immediacy. | QT-A01.03 |
| Decision | intent | The chosen action (side, quantity, limit, reason) before an order is sent. It changes neither cash nor holdings. | QT-A01.04 |
| Double-entry ledger | postings | Bookkeeping where every confirmed trade moves equal and opposite value across both sides (cash and units, buyer and seller). | QT-A01.01 |
| Equity (marked value) | $E = C + q \cdot M$ | Cash plus signed units multiplied by a declared mark price $M$ (which may differ from the next executable price). | QT-A01.01 |
| Fill (execution) | immutable execution ID | A confirmed match between a buyer and seller for a specific quantity at an executable price. Only a fill changes cash and position. | QT-A01.04 |
| Limit price | $L$ (price ticks) | Worst price a trader accepts: maximum price for a buy, minimum price for a sell. | QT-A01.01 |
| Mark price | $M$ (price ticks) | Reference price used to value an open position on paper. Does not guarantee you can sell at $M$. | QT-A01.01 |
| Order | client/venue ID | A formal instruction sent to a venue or broker specifying instrument, side, quantity, limit, and lifetime. | QT-A01.04 |
| Partial fill | event | A fill for fewer units than the full order quantity, leaving the remainder working (or later cancelled). | QT-A01.04 |
| Position | $q$ (signed integer units) | Net holding after all confirmed fills: positive for long, zero for flat, negative for short. | QT-A01.04 |
| Realised P&L | cash (minor units) | Profit or loss locked in by closing a position (difference between cash received and cash paid, less fees). | QT-A01.01 |
| Reserved cash | cash (minor units) | Buying power temporarily earmarked for an open buy order. Still belongs to the buyer until a fill occurs. | QT-A01.01 |
| Signal | forecast | An estimate or rule output suggesting direction or size; distinct from order routing, execution, and reconciliation. | QT-A01.05 |
| Systematic system | pipeline | Rules written down explicitly so that data, signals, risk limits, execution, and reconciliation run repeatably and can be audited. | QT-A01.05 |
