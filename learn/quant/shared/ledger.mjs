/**
 * learn/quant/shared/ledger.mjs — Deterministic integer-unit trade-ticket & double-entry ledger.
 *
 * Conventions (QUANT-PLAN §5):
 *   - Prices are integer ticks (minor currency units per share, e.g. cents: 700 = 7.00).
 *   - Quantities are integer lots/shares.
 *   - Cash, reserves, receivables, payables, and fees are integer minor units.
 *   - No floating-point arithmetic inside booking/conservation checks.
 */

export function createParty(id, role, cashMinor, units = 0) {
  if (!Number.isSafeInteger(cashMinor)) throw new Error(`cashMinor must be a safe integer for ${id}`);
  if (!Number.isSafeInteger(units)) throw new Error(`units must be a safe integer for ${id}`);
  return {
    id,
    role,
    cash: cashMinor,
    reservedCash: 0,
    units,
    reservedUnits: 0
  };
}

export function createSimState({ buyerCash, sellerUnits, markTicks, feeMinor = 0 }) {
  return {
    seq: 0,
    markTicks,
    feeMinor,
    parties: {
      buyer: createParty('buyer', 'buyer', buyerCash, 0),
      seller: createParty('seller', 'seller', 0, sellerUnits),
      venue: createParty('venue', 'broker/venue', 0, 0)
    },
    orders: {},
    fills: [],
    seenFillIds: new Set(),
    journal: [],
    rejected: []
  };
}

export function snapshot(state, eventLabel) {
  const b = state.parties.buyer;
  const s = state.parties.seller;
  const v = state.parties.venue;
  const totalCash = b.cash + s.cash + v.cash;
  const totalUnits = b.units + s.units + v.units;
  const mark = state.markTicks;
  return {
    seq: state.seq,
    event: eventLabel,
    markTicks: mark,
    buyer: {
      cash: b.cash,
      reservedCash: b.reservedCash,
      availableCash: b.cash - b.reservedCash,
      units: b.units,
      equity: b.cash + b.units * mark
    },
    seller: {
      cash: s.cash,
      units: s.units,
      reservedUnits: s.reservedUnits,
      equity: s.cash + s.units * mark
    },
    venue: {
      cash: v.cash,
      units: v.units
    },
    conservation: {
      totalCash,
      totalUnits
    }
  };
}

export function applyEvent(state, ev) {
  const nextSeq = state.seq + 1;
  const reject = (code, reason) => {
    const rec = { seq: nextSeq, event: ev, code, reason };
    state.rejected.push(rec);
    state.seq = nextSeq;
    return { ok: false, reason, code, snapshot: snapshot(state, `REJECT:${code}`) };
  };

  if (ev.type === 'decision') {
    state.seq = nextSeq;
    state.journal.push({ seq: nextSeq, type: 'decision', note: ev.note || '', cashDelta: 0, unitDelta: 0 });
    return { ok: true, snapshot: snapshot(state, ev.label || 'Decision logged (no order sent)') };
  }

  if (ev.type === 'submit_order') {
    const { orderId, side, qty, limitTicks } = ev;
    if (!orderId || state.orders[orderId]) return reject('DUP_ORDER', `Order ID "${orderId}" is missing or already exists.`);
    if (side !== 'buy' && side !== 'sell') return reject('BAD_SIDE', `Side must be buy or sell, got "${side}".`);
    if (!Number.isSafeInteger(qty) || qty <= 0) return reject('BAD_QTY', 'Order quantity must be a positive integer.');
    if (!Number.isSafeInteger(limitTicks) || limitTicks <= 0) return reject('BAD_PRICE', 'Limit price must be a positive integer tick.');

    const party = side === 'buy' ? state.parties.buyer : state.parties.seller;
    if (side === 'buy') {
      const need = qty * limitTicks + state.feeMinor;
      if (party.cash - party.reservedCash < need) {
        return reject('INSUFFICIENT_CASH', `Available cash ${party.cash - party.reservedCash} is below required reserve ${need}.`);
      }
      party.reservedCash += need;
      state.orders[orderId] = { orderId, side, qty, limitTicks, filled: 0, cancelled: 0, remaining: qty, status: 'working', reservedPerUnit: limitTicks, reservedFee: state.feeMinor };
    } else {
      if (party.units - party.reservedUnits < qty) {
        return reject('INSUFFICIENT_UNITS', `Available units ${party.units - party.reservedUnits} is below order qty ${qty}.`);
      }
      party.reservedUnits += qty;
      state.orders[orderId] = { orderId, side, qty, limitTicks, filled: 0, cancelled: 0, remaining: qty, status: 'working', reservedPerUnit: 0, reservedFee: 0 };
    }
    state.seq = nextSeq;
    state.journal.push({
      seq: nextSeq,
      type: 'submit_order',
      orderId,
      side,
      qty,
      limitTicks,
      ownershipChanged: false,
      cashDelta: 0,
      unitDelta: 0
    });
    return { ok: true, snapshot: snapshot(state, ev.label || `Order ${orderId} submitted (${side} ${qty} @ ${limitTicks})`) };
  }

  if (ev.type === 'fill') {
    const { fillId, orderId, qty, priceTicks, feeMinor = 0 } = ev;
    if (!fillId) return reject('MISSING_FILL_ID', 'Fill ID is required.');
    if (state.seenFillIds.has(fillId)) {
      return reject('DUP_FILL', `Duplicate fill ID "${fillId}" ignored to prevent double booking.`);
    }
    const order = state.orders[orderId];
    if (!order) return reject('UNKNOWN_ORDER', `Order "${orderId}" not found.`);
    if (!Number.isSafeInteger(qty) || qty <= 0) return reject('BAD_QTY', 'Fill quantity must be a positive integer.');
    if (qty > order.remaining) return reject('OVERFILL', `Fill qty ${qty} exceeds remaining qty ${order.remaining}.`);
    if (!Number.isSafeInteger(priceTicks) || priceTicks <= 0) return reject('BAD_PRICE', 'Fill price must be a positive integer tick.');
    if (order.side === 'buy' && priceTicks > order.limitTicks) {
      return reject('LIMIT_BREACH', `Buy fill price ${priceTicks} exceeds limit ${order.limitTicks}.`);
    }
    if (order.side === 'sell' && priceTicks < order.limitTicks) {
      return reject('LIMIT_BREACH', `Sell fill price ${priceTicks} is below limit ${order.limitTicks}.`);
    }
    if (!Number.isSafeInteger(feeMinor) || feeMinor < 0) return reject('BAD_FEE', 'Fee must be a non-negative integer.');

    const notional = qty * priceTicks;
    const b = state.parties.buyer;
    const s = state.parties.seller;
    const v = state.parties.venue;

    if (order.side === 'buy') {
      // Double-entry: buyer pays notional (+ fee to venue), seller receives notional, units move seller -> buyer
      const releaseCash = qty * order.reservedPerUnit + (order.filled === 0 ? order.reservedFee : 0);
      b.reservedCash = Math.max(0, b.reservedCash - releaseCash);
      b.cash -= notional + feeMinor;
      b.units += qty;
      s.cash += notional;
      s.units -= qty;
      v.cash += feeMinor;
    } else {
      // Closing / resale by the original buyer or sale by seller:
      // Convention: order.side === 'sell' moves units from seller party to buyer party
      s.reservedUnits = Math.max(0, s.reservedUnits - qty);
      s.units -= qty;
      s.cash += notional - feeMinor;
      b.units += qty;
      b.cash -= notional;
      v.cash += feeMinor;
    }

    order.filled += qty;
    order.remaining -= qty;
    order.status = order.remaining === 0 ? 'filled' : 'partial';
    state.seenFillIds.add(fillId);
    state.fills.push({ fillId, orderId, qty, priceTicks, feeMinor, notional });
    state.markTicks = ev.markTicks !== undefined ? ev.markTicks : priceTicks;
    state.seq = nextSeq;
    state.journal.push({
      seq: nextSeq,
      type: 'fill',
      fillId,
      orderId,
      side: order.side,
      qty,
      priceTicks,
      notional,
      feeMinor,
      ownershipChanged: true
    });
    return { ok: true, snapshot: snapshot(state, ev.label || `Fill ${fillId}: ${order.side} ${qty} @ ${priceTicks}`) };
  }

  if (ev.type === 'cancel_request') {
    const order = state.orders[ev.orderId];
    if (!order) return reject('UNKNOWN_ORDER', `Order "${ev.orderId}" not found.`);
    if (order.remaining === 0) return reject('NOTHING_TO_CANCEL', `Order "${ev.orderId}" has no remaining quantity.`);
    // A cancel request alone does NOT release reserved buying power or change ownership!
    state.seq = nextSeq;
    state.journal.push({ seq: nextSeq, type: 'cancel_request', orderId: ev.orderId, releasedReserve: false, ownershipChanged: false });
    return { ok: true, snapshot: snapshot(state, ev.label || `Cancel requested for ${ev.orderId} (pending confirmation)`) };
  }

  if (ev.type === 'cancel_confirm') {
    const order = state.orders[ev.orderId];
    if (!order) return reject('UNKNOWN_ORDER', `Order "${ev.orderId}" not found.`);
    if (order.remaining === 0) return reject('NOTHING_TO_CANCEL', `Order "${ev.orderId}" already complete.`);
    const rem = order.remaining;
    if (order.side === 'buy') {
      const release = rem * order.reservedPerUnit + (order.filled === 0 ? order.reservedFee : 0);
      state.parties.buyer.reservedCash = Math.max(0, state.parties.buyer.reservedCash - release);
    } else {
      state.parties.seller.reservedUnits = Math.max(0, state.parties.seller.reservedUnits - rem);
    }
    order.cancelled += rem;
    order.remaining = 0;
    order.status = order.filled > 0 ? 'partial_cancelled' : 'cancelled';
    state.seq = nextSeq;
    state.journal.push({ seq: nextSeq, type: 'cancel_confirm', orderId: ev.orderId, cancelledQty: rem, ownershipChanged: false });
    return { ok: true, snapshot: snapshot(state, ev.label || `Cancel confirmed for ${ev.orderId} (${rem} unfilled)`) };
  }

  if (ev.type === 'mark') {
    if (!Number.isSafeInteger(ev.markTicks) || ev.markTicks <= 0) return reject('BAD_PRICE', 'Mark price must be positive integer ticks.');
    state.markTicks = ev.markTicks;
    state.seq = nextSeq;
    state.journal.push({ seq: nextSeq, type: 'mark', markTicks: ev.markTicks, cashDelta: 0, unitDelta: 0 });
    return { ok: true, snapshot: snapshot(state, ev.label || `Market mark updated to ${ev.markTicks}`) };
  }

  return reject('UNKNOWN_EVENT', `Unsupported event type "${ev.type}".`);
}

export function replayEvents(initial, events) {
  const state = createSimState(initial);
  const steps = [snapshot(state, 'Start')];
  for (const ev of events) {
    steps.push(applyEvent(state, ev));
  }
  return { state, steps };
}
