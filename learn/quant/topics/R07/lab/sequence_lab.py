"""R07 Lab: Causal attention mask, future-perturbation test, provenance & compute cost.

All data are synthetic and offline (Python stdlib + NumPy).
Run: python learn/quant/topics/R07/lab/sequence_lab.py
"""

from __future__ import annotations

import math
import numpy as np


def softmax(x: np.ndarray) -> np.ndarray:
    shifted = x - np.max(x, axis=-1, keepdims=True)
    ex = np.exp(shifted)
    return ex / np.sum(ex, axis=-1, keepdims=True)


def self_attention(seq: np.ndarray, w_q: np.ndarray, w_k: np.ndarray, w_v: np.ndarray, causal: bool) -> np.ndarray:
    """Scaled dot-product self-attention with optional lower-triangular causal -inf mask."""
    q = seq @ w_q
    k = seq @ w_k
    v = seq @ w_v
    d = q.shape[-1]
    logits = (q @ k.T) / math.sqrt(d)
    if causal:
        t_len = seq.shape[0]
        future_mask = np.triu(np.ones((t_len, t_len), dtype=bool), k=1)
        logits = np.where(future_mask, -np.inf, logits)
    attn = softmax(logits)
    if causal:
        assert np.allclose(np.triu(attn, k=1), 0.0)
    return attn @ v


def conv1d_3(signal: np.ndarray, kernel: np.ndarray, causal: bool) -> np.ndarray:
    """Apply a length-3 1D convolution with causal left-pad vs leaking symmetric pad."""
    assert len(kernel) == 3
    if causal:
        padded = np.concatenate([[0.0, 0.0], signal])
    else:
        padded = np.concatenate([[0.0], signal, [0.0]])
    return np.array([float(np.dot(kernel, padded[i : i + 3])) for i in range(len(signal))])


def classify_provenance(pretrain_cutoff: str | None, test_start: str) -> str:
    """Classify foundation-model evaluation status from pretraining cutoff metadata."""
    if pretrain_cutoff is None:
        return "EXPLORATORY"
    if pretrain_cutoff >= test_start:
        return "CONTAMINATED"
    return "CLEAN_POST_CUTOFF"


def lab_sheet() -> None:
    """The hand cases from the lab sheet."""
    ker = np.array([0.2, 0.5, 0.3])
    sig = np.array([1.0, 2.0, 3.0, 4.0, 5.0])
    print(f"sheet_conv: causal={np.round(conv1d_3(sig, ker, True), 2).tolist()} centred={np.round(conv1d_3(sig, ker, False), 2).tolist()}")
    values = np.array([5.0, 1.0, 3.0, 40.0])
    scores = np.array([1.0, 0.0, 2.0, 2.0])  # scores of step 2 for steps 1 to 4
    later = np.array([False, False, True, True])
    for name, sc in (("no_mask", scores), ("zero_mask", np.where(later, 0.0, scores)), ("inf_mask", np.where(later, -np.inf, scores))):
        weights = softmax(sc)
        changed = values.copy()
        changed[3] = 0.0
        print(f"sheet_attention_{name}: out={weights @ values:.3f} after_changing_step4={weights @ changed:.3f}")
    real = np.array([100, 102, 101, 104, 103, 105], dtype=float)
    big = np.array([101, 101.5, 102, 103.5, 104])
    print(f"sheet_mae: last_value={np.mean(np.abs(real[1:] - real[:-1])):.2f} big_model={np.mean(np.abs(real[1:] - big)):.2f}")


def main() -> None:
    lab_sheet()
    rng = np.random.default_rng(101)
    t_len, d_model = 8, 4
    seq_a = rng.normal(0.0, 1.0, size=(t_len, d_model))
    # Corrupt every step strictly AFTER t = 3
    t_cut = 3
    seq_b = seq_a.copy()
    seq_b[t_cut + 1 :] += 999.0

    w_q = rng.normal(0.0, 0.5, size=(d_model, d_model))
    w_k = rng.normal(0.0, 0.5, size=(d_model, d_model))
    w_v = rng.normal(0.0, 0.5, size=(d_model, d_model))

    # 1. Future-perturbation test on attention: unmasked must fail, causal must pass
    out_unmasked_a = self_attention(seq_a, w_q, w_k, w_v, causal=False)
    out_unmasked_b = self_attention(seq_b, w_q, w_k, w_v, causal=False)
    leak_diff = float(np.max(np.abs(out_unmasked_a[: t_cut + 1] - out_unmasked_b[: t_cut + 1])))
    assert leak_diff > 0.1

    out_causal_a = self_attention(seq_a, w_q, w_k, w_v, causal=True)
    out_causal_b = self_attention(seq_b, w_q, w_k, w_v, causal=True)
    causal_diff = float(np.max(np.abs(out_causal_a[: t_cut + 1] - out_causal_b[: t_cut + 1])))
    assert causal_diff == 0.0

    # 2. Left-padded causal conv1d vs leaking symmetric conv1d
    sig_a = np.array([1.0, 2.0, 3.0, 4.0, 5.0])
    sig_b = np.array([1.0, 2.0, 3.0, 999.0, 999.0])
    ker = np.array([0.2, 0.5, 0.3])
    conv_sym_diff = float(np.max(np.abs(conv1d_3(sig_a, ker, False)[:3] - conv1d_3(sig_b, ker, False)[:3])))
    conv_caus_diff = float(np.max(np.abs(conv1d_3(sig_a, ker, True)[:3] - conv1d_3(sig_b, ker, True)[:3])))
    assert conv_sym_diff > 100.0
    assert conv_caus_diff == 0.0

    # 3. Pretraining cutoff provenance check
    assert classify_provenance(None, "2024-01-01") == "EXPLORATORY"
    assert classify_provenance("2024-06-01", "2024-01-01") == "CONTAMINATED"
    assert classify_provenance("2023-12-31", "2024-01-01") == "CLEAN_POST_CUTOFF"

    # 4. Net value after training + inference compute costs
    net_ridge = 8000 - 200
    net_heavy = 20000 - 25000
    assert net_ridge > net_heavy

    print(f"attention_leak_diff: unmasked={leak_diff:.4f} vs causal={causal_diff:.1f}")
    print(f"conv1d_leak_diff: symmetric={conv_sym_diff:.1f} vs causal_left={conv_caus_diff:.1f}")
    print("provenance: None->EXPLORATORY overlap->CONTAMINATED prior->CLEAN_POST_CUTOFF")
    print(f"net_after_compute: ridge={net_ridge} vs heavy={net_heavy}")
    print("R07 sequence_lab.py PASS")


if __name__ == "__main__":
    main()
