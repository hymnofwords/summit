/**
 * Build-time TeX -> MathML Core converter (LEARN-ARCHITECTURE §7.2).
 * Zero dependencies. Covers the complete §7.2 TeX subset + environments.
 * Throws a clear error with the offending command on unsupported TeX commands.
 */

function esc(s) {
  return String(s ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;');
}

const GREEK_LOWER = {
  alpha: 'α', beta: 'β', gamma: 'γ', delta: 'δ', epsilon: 'ϵ', varepsilon: 'ε',
  zeta: 'ζ', eta: 'η', theta: 'θ', vartheta: 'ϑ', iota: 'ι', kappa: 'κ',
  lambda: 'λ', mu: 'μ', nu: 'ν', xi: 'ξ', pi: 'π', varpi: 'ϖ',
  rho: 'ρ', varrho: 'ϱ', sigma: 'σ', varsigma: 'ς', tau: 'τ', upsilon: 'υ',
  phi: 'ϕ', varphi: 'φ', chi: 'χ', psi: 'ψ', omega: 'ω'
};

const GREEK_UPPER = {
  Gamma: 'Γ', Delta: 'Δ', Theta: 'Θ', Lambda: 'Λ', Xi: 'Ξ',
  Pi: 'Π', Sigma: 'Σ', Upsilon: 'Υ', Phi: 'Φ', Psi: 'Ψ', Omega: 'Ω'
};

const SYMBOLS_MO = {
  boxtimes: '⊠', bigstar: '★',
  le: '≤', leq: '≤', ge: '≥', geq: '≥', ne: '≠', neq: '≠',
  approx: '≈', equiv: '≡', sim: '∼', simeq: '≃', cong: '≅', propto: '∝',
  mid: '∣', nmid: '∤', cdot: '⋅', times: '×', div: '÷', pm: '±', mp: '∓',
  circ: '∘', oplus: '⊕', otimes: '⊗', ast: '∗', star: '⋆',
  lfloor: '⌊', rfloor: '⌋', lceil: '⌈', rceil: '⌉', langle: '⟨', rangle: '⟩',
  to: '→', rightarrow: '→', leftarrow: '←', gets: '←', leftrightarrow: '↔',
  Rightarrow: '⇒', implies: '⇒', Leftarrow: '⇐', iff: '⇔', Leftrightarrow: '⇔', mapsto: '↦',
  in: '∈', notin: '∉', ni: '∋', subseteq: '⊆', subset: '⊂', supseteq: '⊇', supset: '⊃',
  cup: '∪', cap: '∩', setminus: '∖', sqcup: '⊔', sqcap: '⊓',
  forall: '∀', exists: '∃', nexists: '∄', neg: '¬', lnot: '¬', land: '∧', wedge: '∧', lor: '∨', vee: '∨',
  ldots: '…', dots: '…', cdots: '⋯', vdots: '⋮', ddots: '⋱',
  bmod: 'mod', coloneqq: '≔', colon: ':', lvert: '|', rvert: '|', lVert: '‖', rVert: '‖',
  '{': '{', '}': '}', '|': '‖', '%': '%', '&': '&', '_': '_', '$': '$', '#': '#',
  partial: '∂', nabla: '∇', prime: '′', top: '⊤', bot: '⊥', vdash: '⊢', models: '⊨',
  lt: '<', gt: '>', lbrace: '{', rbrace: '}', lbrack: '[', rbrack: ']', vert: '|', And: '&', and: '∧', or: '∨', backslash: '\\',
  leqslant: '⩽', geqslant: '⩾', leqq: '≦', geqq: '≧', nleq: '≰', ngeq: '≱', ll: '≪', gg: '≫', doteq: '≐', prec: '≺', succ: '≻', preceq: '⪯', succeq: '⪰',
  dagger: '†', ddagger: '‡', odot: '⊙', boxplus: '⊞', barwedge: '⊼', sharp: '♯', flat: '♭', leadsto: '⇝', diamond: '⋄', spadesuit: '♠', heartsuit: '♥', diamondsuit: '♦', clubsuit: '♣', S: '§', angle: '∠', bullet: '•', bigcirc: '◯', triangle: '△', square: '□', parallel: '∥', perp: '⊥',
  dotsc: '…', dotsb: '⋯', dotsm: '⋯', uparrow: '↑', downarrow: '↓', longrightarrow: '⟶', longleftarrow: '⟵', longleftrightarrow: '⟷', Longrightarrow: '⟹', subsetneq: '⊊', therefore: '∴', because: '∵'
};

const SYMBOLS_MI = {
  infty: '∞', emptyset: '∅', varnothing: '∅', aleph: 'ℵ', ell: 'ℓ', hbar: 'ℏ',
  Re: 'ℜ', Im: 'ℑ', wp: '℘'
};

const BIG_OPS = {
  sum: '∑', prod: '∏', int: '∫', iint: '∬', oint: '∮',
  bigcup: '⋃', bigcap: '⋂', bigoplus: '⨁', bigotimes: '⨂', bigvee: '⋁', bigwedge: '⋀'
};

const NAMED_FUNCS = new Set([
  'log', 'ln', 'lg', 'min', 'max', 'gcd', 'lcm', 'sin', 'cos', 'tan', 'cot', 'sec', 'csc',
  'arcsin', 'arccos', 'arctan', 'sinh', 'cosh', 'tanh', 'exp', 'lim', 'limsup', 'liminf',
  'sup', 'inf', 'arg', 'det', 'deg', 'dim', 'ker', 'hom', 'Pr', 'mod', 'poly', 'polylog', 'rank'
]);

const SPACES = {
  ',': '0.167em', ':': '0.222em', ';': '0.278em', '!': '-0.167em',
  ' ': '0.25em', '>': '0.222em', thinspace: '0.167em', space: '0.25em', enspace: '0.5em', quad: '1em', qquad: '2em'
};

const ACCENTS = {
  overline: ['mover', '<mo stretchy="true">¯</mo>'],
  bar: ['mover', '<mo>¯</mo>'],
  underline: ['munder', '<mo stretchy="true">_</mo>'],
  hat: ['mover', '<mo>^</mo>'],
  widehat: ['mover', '<mo stretchy="true">^</mo>'],
  tilde: ['mover', '<mo>~</mo>'],
  widetilde: ['mover', '<mo stretchy="true">~</mo>'],
  overrightarrow: ['mover', '<mo stretchy="true">→</mo>'],
  vec: ['mover', '<mo>→</mo>'],
  dot: ['mover', '<mo>˙</mo>'],
  ddot: ['mover', '<mo>¨</mo>']
};

const BLACKBOARD = {
  N: 'ℕ', Z: 'ℤ', Q: 'ℚ', R: 'ℝ', C: 'ℂ', P: 'ℙ', E: '𝔼', F: '𝔽', H: 'ℍ', K: '𝕂', '1': '𝟙'
};

const CALLIGRAPHIC = {
  A: '𝒜', B: 'ℬ', C: '𝒞', D: '𝒟', E: 'ℰ', F: 'ℱ', G: '𝒢', H: 'ℋ', I: 'ℐ', J: '𝒥',
  K: '𝒦', L: 'ℒ', M: 'ℳ', N: '𝒩', O: '𝒪', P: '𝒫', Q: '𝒬', R: 'ℛ', S: '𝒮', T: '𝒯',
  U: '𝒰', V: '𝒱', W: '𝒲', X: '𝒳', Y: '𝒴', Z: '𝒵'
};

const ENV_DELIMS = {
  pmatrix: ['(', ')'],
  bmatrix: ['[', ']'],
  vmatrix: ['|', '|'],
  Bmatrix: ['{', '}'],
  Vmatrix: ['‖', '‖'],
  matrix: ['', ''],
  smallmatrix: ['', ''],
  cases: ['{', ''],
  aligned: ['', ''],
  align: ['', ''],
  'align*': ['', ''],
  alignat: ['', ''],
  gather: ['', ''],
  split: ['', ''],
  array: ['', '']
};

const TEXT_GROUPS = {
  text: '', pu: '', textrm: '', textnormal: '', mbox: '', texttt: 'monospace', textbf: 'bold', textit: 'italic', textsf: 'sans-serif'
};
// Old switches: they style everything up to the end of the group.
const STYLE_SWITCHES = { tt: 'monospace', bf: 'bold', it: 'italic', sf: 'sans-serif', cal: 'script', rm: 'normal' };

function tokenizeTex(input) {
  const tokens = [];
  const s = String(input || '');
  let i = 0;
  let textDepth = 0;
  const n = s.length;

  while (i < n) {
    const ch = s[i];
    if (ch === ' ' || ch === '\t' || ch === '\r' || ch === '\n') {
      if (textDepth > 0) tokens.push({ type: 'ident', value: '\u00a0' });
      i++;
      continue;
    }
    if (ch === '\\') {
      if (i + 1 >= n) throw new Error('Trailing backslash in TeX expression.');
      const next = s[i + 1];
      if (next === '\\') {
        tokens.push({ type: 'cr', value: '\\\\' });
        i += 2;
        continue;
      }
      if ((next >= 'a' && next <= 'z') || (next >= 'A' && next <= 'Z')) {
        let j = i + 1;
        while (j < n && ((s[j] >= 'a' && s[j] <= 'z') || (s[j] >= 'A' && s[j] <= 'Z'))) j++;
        const cmd = s.slice(i + 1, j);
        if (cmd === 'verb' && j < n) {
          const end = s.indexOf(s[j], j + 1);
          if (end < 0) throw new Error('Unclosed \\verb in TeX expression.');
          tokens.push({ type: 'verb', value: s.slice(j + 1, end) });
          i = end + 1;
          continue;
        }
        if (cmd === 'cr') {
          tokens.push({ type: 'cr', value: '\\\\' });
          i = j;
          continue;
        }
        tokens.push({ type: 'cmd', value: cmd });
        i = j;
        // Spaces inside \text{...} are part of the text; everywhere else TeX ignores them.
        if (TEXT_GROUPS[cmd] !== undefined && s[i] === '{') {
          textDepth = 1;
          tokens.push({ type: '{', value: '{' });
          i++;
        }
        continue;
      }
      tokens.push({ type: 'cmd', value: next });
      i += 2;
      continue;
    }
    if (ch === '{' || ch === '}' || ch === '[' || ch === ']' || ch === '^' || ch === '_' || ch === '&') {
      if (textDepth > 0) textDepth += ch === '{' ? 1 : ch === '}' ? -1 : 0;
      tokens.push({ type: ch, value: ch });
      i++;
      continue;
    }
    if ((ch >= '0' && ch <= '9')) {
      let j = i + 1;
      while (j < n && ((s[j] >= '0' && s[j] <= '9') || (s[j] === '.' && j + 1 < n && s[j + 1] >= '0' && s[j + 1] <= '9'))) j++;
      tokens.push({ type: 'num', value: s.slice(i, j) });
      i = j;
      continue;
    }
    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
      tokens.push({ type: 'ident', value: ch });
      i++;
      continue;
    }
    tokens.push({ type: 'op', value: ch });
    i++;
  }
  return tokens;
}

class TexParser {
  constructor(tokens, rawTex, displayMode) {
    this.tokens = tokens;
    this.pos = 0;
    this.rawTex = rawTex;
    this.displayMode = displayMode;
  }

  peek(offset = 0) {
    return this.tokens[this.pos + offset] || null;
  }

  next() {
    return this.tokens[this.pos++] || null;
  }

  parseSequence(stopCheck = () => false) {
    const items = [];
    while (this.pos < this.tokens.length && !stopCheck(this.peek())) {
      const infix = this.peek();
      if (infix.type === 'cmd' && (infix.value === 'over' || infix.value === 'choose')) {
        this.next();
        const top = `<mrow>${items.join('')}</mrow>`;
        const bottom = this.parseSequence(stopCheck);
        return infix.value === 'over'
          ? `<mfrac>${top}${bottom}</mfrac>`
          : `<mrow><mo stretchy="true">(</mo><mfrac linethickness="0">${top}${bottom}</mfrac><mo stretchy="true">)</mo></mrow>`;
      }
      const atom = this.parseScriptedAtom();
      items.push(atom.xml);
      if (atom.isNamedFunc && this.pos < this.tokens.length && !stopCheck(this.peek())) {
        const nxt = this.peek();
        if (nxt && nxt.type !== 'op' && nxt.type !== '&' && nxt.type !== 'cr' && nxt.type !== '}' && nxt.type !== ']') {
          items.push('<mo rspace="0.1667em">&#x2061;</mo>');
        }
      }
    }
    if (items.length === 0) return '<mrow></mrow>';
    if (items.length === 1) return items[0];
    return `<mrow>${items.join('')}</mrow>`;
  }

  parseScriptedAtom() {
    // "^{th}" or "_i" at the start hangs on the text before the formula.
    const first = this.peek()?.type;
    const baseInfo = first === '^' || first === '_' ? { xml: '<mrow></mrow>' } : this.parseAtom();
    let sub = null;
    let sup = null;
    let forceLimits = baseInfo.isBrace || (baseInfo.isBigOp && this.displayMode);

    while (this.pos < this.tokens.length) {
      const t = this.peek();
      if (t.type === 'cmd' && t.value === 'limits') {
        this.next();
        forceLimits = true;
        continue;
      }
      if (t.type === 'cmd' && t.value === 'nolimits') {
        this.next();
        forceLimits = false;
        continue;
      }
      if (t.type === '_') {
        this.next();
        sub = this.parseArg();
        continue;
      }
      if (t.type === '^') {
        this.next();
        sup = this.parseArg();
        continue;
      }
      break;
    }

    let xml = baseInfo.xml;
    if (sub && sup) {
      xml = forceLimits
        ? `<munderover>${baseInfo.xml}${sub}${sup}</munderover>`
        : `<msubsup>${baseInfo.xml}${sub}${sup}</msubsup>`;
    } else if (sub) {
      xml = forceLimits
        ? `<munder>${baseInfo.xml}${sub}</munder>`
        : `<msub>${baseInfo.xml}${sub}</msub>`;
    } else if (sup) {
      xml = forceLimits
        ? `<mover>${baseInfo.xml}${sup}</mover>`
        : `<msup>${baseInfo.xml}${sup}</msup>`;
    }
    return { xml, isNamedFunc: Boolean(baseInfo.isNamedFunc) };
  }

  parseArg() {
    const t = this.peek();
    if (!t) throw new Error('Unexpected end of TeX argument.');
    if (t.type === '{') {
      this.next();
      const inner = this.parseSequence((tk) => tk.type === '}');
      const close = this.next();
      if (!close || close.type !== '}') throw new Error('Unclosed "{" in TeX expression.');
      return inner;
    }
    return this.parseAtom().xml;
  }

  parseRawGroupText() {
    const t = this.next();
    if (t && ['ident', 'num'].includes(t.type)) return t.value;
    if (!t || t.type !== '{') throw new Error('Expected "{" group in TeX command.');
    let depth = 1;
    const parts = [];
    while (this.pos < this.tokens.length && depth > 0) {
      const cur = this.next();
      if (cur.type === '{') { depth++; parts.push('{'); }
      else if (cur.type === '}') { depth--; if (depth > 0) parts.push('}'); }
      else if (cur.type === 'cmd') {
        if (GREEK_LOWER[cur.value]) parts.push(GREEK_LOWER[cur.value]);
        else if (GREEK_UPPER[cur.value]) parts.push(GREEK_UPPER[cur.value]);
        else if (SYMBOLS_MO[cur.value]) parts.push(SYMBOLS_MO[cur.value]);
        else if (cur.value === ' ') parts.push(' ');
        else parts.push(cur.value);
      } else {
        parts.push(cur.value);
      }
    }
    if (depth !== 0) throw new Error('Unclosed "{" group in TeX command.');
    return parts.join('');
  }

  parseOptionalBracketArg() {
    if (this.peek()?.type !== '[') return null;
    this.next();
    const inner = this.parseSequence((tk) => tk.type === ']');
    const close = this.next();
    if (!close || close.type !== ']') throw new Error('Unclosed "[" optional argument in TeX.');
    return inner;
  }

  parseDelimiter() {
    const t = this.next();
    if (!t) throw new Error('Expected delimiter after \\left or \\right.');
    if (t.type === 'op' && t.value === '.') return '';
    if (t.type === 'cmd') {
      if (SYMBOLS_MO[t.value]) return SYMBOLS_MO[t.value];
      throw new Error(`Unsupported delimiter command "\\${t.value}".`);
    }
    return t.value;
  }

  parseAtom() {
    const t = this.next();
    if (!t) throw new Error('Unexpected end of TeX expression.');

    if (t.type === '{') {
      const inner = this.parseSequence((tk) => tk.type === '}');
      const close = this.next();
      if (!close || close.type !== '}') throw new Error('Unclosed "{" in TeX expression.');
      return { xml: inner, isBigOp: false };
    }
    if (t.type === 'verb') return { xml: `<mtext mathvariant="monospace">${esc(t.value)}</mtext>`, isBigOp: false };
    if (t.value === '~') return { xml: '<mspace width="0.25em"/>', isBigOp: false };
    if (t.type === 'num') return { xml: `<mn>${esc(t.value)}</mn>`, isBigOp: false };
    if (t.type === 'ident') return { xml: `<mi>${esc(t.value)}</mi>`, isBigOp: false };
    if (t.type === 'op' || t.type === '[' || t.type === ']') {
      const mapped = t.value === '-' ? '−' : t.value;
      // Only \left and \right make brackets grow, as in TeX.
      return { xml: `<mo${'()[]|'.includes(mapped) ? ' stretchy="false"' : ''}>${esc(mapped)}</mo>`, isBigOp: false };
    }
    if (t.type === 'cmd') return this.parseCommand(t.value);
    throw new Error(`Unexpected token "${t.value}" in TeX expression.`);
  }

  parseCommand(cmd) {
    if (GREEK_LOWER[cmd]) return { xml: `<mi>${GREEK_LOWER[cmd]}</mi>`, isBigOp: false };
    if (GREEK_UPPER[cmd]) return { xml: `<mi mathvariant="normal">${GREEK_UPPER[cmd]}</mi>`, isBigOp: false };
    if (SYMBOLS_MI[cmd]) return { xml: `<mi>${SYMBOLS_MI[cmd]}</mi>`, isBigOp: false };
    if (SYMBOLS_MO[cmd]) {
      const isFence = ['lfloor', 'rfloor', 'lceil', 'rceil', 'langle', 'rangle', '{', '}', '|', 'lvert', 'rvert', 'lVert', 'rVert', 'lbrace', 'rbrace', 'lbrack', 'rbrack', 'vert'].includes(cmd);
      return { xml: isFence ? `<mo fence="true" stretchy="false">${esc(SYMBOLS_MO[cmd])}</mo>` : `<mo>${esc(SYMBOLS_MO[cmd])}</mo>`, isBigOp: false };
    }
    if (BIG_OPS[cmd]) return { xml: `<mo largeop="true" movablelimits="true">${BIG_OPS[cmd]}</mo>`, isBigOp: true };
    if (SPACES[cmd]) return { xml: `<mspace width="${SPACES[cmd]}"/>`, isBigOp: false };

    if (NAMED_FUNCS.has(cmd)) {
      const isLimitOp = cmd === 'lim' || cmd === 'limsup' || cmd === 'liminf' || cmd === 'min' || cmd === 'max' || cmd === 'sup' || cmd === 'inf' || cmd === 'gcd';
      return { xml: `<mi mathvariant="normal">${esc(cmd)}</mi>`, isBigOp: isLimitOp, isNamedFunc: true };
    }

    if (cmd === 'frac' || cmd === 'cfrac' || cmd === 'dfrac' || cmd === 'tfrac') {
      const digits = this.peek();
      // "\frac12" means one half
      if (digits?.type === 'num' && /^\d{2,}$/.test(digits.value)) {
        this.tokens.splice(this.pos, 1, { type: 'num', value: digits.value[0] }, { type: 'num', value: digits.value.slice(1) });
      }
      const num = this.parseArg();
      const den = this.parseArg();
      const wrap = cmd === 'dfrac' ? `<mstyle displaystyle="true"><mfrac>${num}${den}</mfrac></mstyle>` : `<mfrac>${num}${den}</mfrac>`;
      return { xml: wrap, isBigOp: false };
    }

    if (cmd === 'binom' || cmd === 'dbinom' || cmd === 'tbinom') {
      const top = this.parseArg();
      const bot = this.parseArg();
      return { xml: `<mrow><mo stretchy="true">(</mo><mfrac linethickness="0">${top}${bot}</mfrac><mo stretchy="true">)</mo></mrow>`, isBigOp: false };
    }

    if (cmd === 'sqrt') {
      const idx = this.parseOptionalBracketArg();
      const rad = this.parseArg();
      return { xml: idx ? `<mroot>${rad}${idx}</mroot>` : `<msqrt>${rad}</msqrt>`, isBigOp: false };
    }

    if (cmd === 'pmod') {
      const arg = this.parseArg();
      return { xml: `<mrow><mspace width="0.4em"/><mo>(</mo><mi mathvariant="normal">mod</mi><mspace width="0.25em"/>${arg}<mo>)</mo></mrow>`, isBigOp: false };
    }

    if (TEXT_GROUPS[cmd] !== undefined) {
      const txt = this.parseRawGroupText();
      const variant = TEXT_GROUPS[cmd] ? ` mathvariant="${TEXT_GROUPS[cmd]}"` : '';
      return { xml: `<mtext${variant}>${esc(txt)}</mtext>`, isBigOp: false };
    }

    if (STYLE_SWITCHES[cmd] && this.peek()?.type !== '{') {
      const inner = this.parseSequence((tk) => tk.type === '}' || tk.type === '&' || tk.type === 'cr' || (tk.type === 'cmd' && tk.value === 'end'));
      return { xml: `<mstyle mathvariant="${STYLE_SWITCHES[cmd]}">${inner}</mstyle>`, isBigOp: false };
    }
    if (cmd === 'tt' || cmd === 'bf' || cmd === 'it' || cmd === 'sf' || cmd === 'cal') {
      return { xml: `<mstyle mathvariant="${STYLE_SWITCHES[cmd]}">${this.parseArg()}</mstyle>`, isBigOp: false };
    }

    // Colours carry no meaning here. Layout commands have nothing to show.
    if (cmd === 'color' || cmd === 'hspace' || cmd === 'vspace' || cmd === 'require') {
      this.parseRawGroupText();
      return { xml: '', isBigOp: false };
    }
    if (cmd === 'textcolor') {
      this.parseRawGroupText();
      return { xml: this.parseArg(), isBigOp: false };
    }
    if (cmd === 'hline') return { xml: '', isBigOp: false };
    if (cmd === 'phantom') return { xml: `<mphantom>${this.parseArg()}</mphantom>`, isBigOp: false };
    if (cmd === 'unicode') {
      const code = Number(`0${this.parseRawGroupText()}`);
      return { xml: `<mtext>${esc(String.fromCodePoint(code))}</mtext>`, isBigOp: false };
    }
    if (cmd === 'enclose') {
      if (this.parseRawGroupText() !== 'circle') throw new Error('Unsupported \\enclose notation.');
      return { xml: `<menclose notation="circle" class="math-circle">${this.parseArg()}</menclose>`, isBigOp: false };
    }
    if (cmd === 'substack' || cmd === 'displaylines') {
      if (this.next()?.type !== '{') throw new Error(`Expected "{" after "\\${cmd}".`);
      const rows = [];
      let end;
      do {
        rows.push(`<mtr><mtd>${this.parseSequence((tk) => tk.type === 'cr' || tk.type === '}')}</mtd></mtr>`);
        end = this.next();
      } while (end?.type === 'cr');
      if (!end) throw new Error('Unclosed "{" in TeX expression.');
      return { xml: `<mtable>${rows.join('')}</mtable>`, isBigOp: false };
    }
    if (cmd === 'mathbin' || cmd === 'mathrel' || cmd === 'mathop' || cmd === 'mathord' || cmd === 'mathopen' || cmd === 'mathclose') return { xml: this.parseArg(), isBigOp: cmd === 'mathop' };

    if (cmd === 'underbrace' || cmd === 'overbrace') {
      const inner = this.parseArg();
      const [tag, mark] = cmd === 'underbrace' ? ['munder', '⏟'] : ['mover', '⏞'];
      return { xml: `<${tag}>${inner}<mo stretchy="true">${mark}</mo></${tag}>`, isBigOp: false, isBrace: true };
    }
    if (cmd === 'overset' || cmd === 'stackrel' || cmd === 'underset') {
      const mark = this.parseArg();
      const base = this.parseArg();
      const tag = cmd === 'underset' ? 'munder' : 'mover';
      return { xml: `<${tag}>${base}${mark}</${tag}>`, isBigOp: false };
    }
    if (cmd === 'xrightarrow' || cmd === 'xleftarrow') {
      const below = this.parseOptionalBracketArg();
      const above = this.parseArg();
      const arrow = `<mo stretchy="true">${cmd === 'xrightarrow' ? '→' : '←'}</mo>`;
      return { xml: below ? `<munderover>${arrow}${below}${above}</munderover>` : `<mover>${arrow}${above}</mover>`, isBigOp: false };
    }

    if (cmd === 'operatorname') {
      const txt = this.parseRawGroupText();
      return { xml: `<mi mathvariant="normal">${esc(txt)}</mi>`, isBigOp: false, isNamedFunc: true };
    }

    if (cmd === 'mathbb' || cmd === 'Bbb') {
      const txt = this.parseRawGroupText();
      const mapped = Array.from(txt).map((c) => BLACKBOARD[c] || c).join('');
      return { xml: `<mi mathvariant="double-struck">${esc(mapped)}</mi>`, isBigOp: false };
    }

    if (cmd === 'mathcal') {
      const txt = this.parseRawGroupText();
      const mapped = Array.from(txt).map((c) => CALLIGRAPHIC[c] || c).join('');
      return { xml: `<mi mathvariant="script">${esc(mapped)}</mi>`, isBigOp: false };
    }

    if (cmd === 'mathbf' || cmd === 'boldsymbol' || cmd === 'bm') {
      const inner = this.parseArg();
      return { xml: `<mstyle mathvariant="bold">${inner}</mstyle>`, isBigOp: false };
    }

    if (cmd === 'mathrm' || cmd === 'rm') {
      const inner = this.parseArg();
      return { xml: `<mstyle mathvariant="normal">${inner}</mstyle>`, isBigOp: false };
    }

    if (cmd === 'mathit' || cmd === 'mathsf' || cmd === 'mathtt') {
      const inner = this.parseArg();
      const variant = cmd === 'mathit' ? 'italic' : cmd === 'mathsf' ? 'sans-serif' : 'monospace';
      return { xml: `<mstyle mathvariant="${variant}">${inner}</mstyle>`, isBigOp: false };
    }

    if (ACCENTS[cmd]) {
      const [tag, mo] = ACCENTS[cmd];
      const inner = this.parseArg();
      return { xml: `<${tag} accent="true">${inner}${mo}</${tag}>`, isBigOp: false };
    }

    if (cmd === 'not') {
      const next = this.peek();
      if (next && next.type === 'cmd' && next.value === 'in') { this.next(); return { xml: '<mo>∉</mo>', isBigOp: false }; }
      if (next && next.type === 'op' && next.value === '=') { this.next(); return { xml: '<mo>≠</mo>', isBigOp: false }; }
      if (next && next.type === 'cmd' && next.value === 'equiv') { this.next(); return { xml: '<mo>≢</mo>', isBigOp: false }; }
      return { xml: '<mo>¬</mo>', isBigOp: false };
    }

    if (cmd === 'left') {
      const openDelim = this.parseDelimiter();
      const inner = this.parseSequence((tk) => tk.type === 'cmd' && tk.value === 'right');
      const rightCmd = this.next();
      if (!rightCmd || rightCmd.type !== 'cmd' || rightCmd.value !== 'right') {
        throw new Error('Missing matching \\right for \\left.');
      }
      const closeDelim = this.parseDelimiter();
      const openXml = openDelim ? `<mo stretchy="true">${esc(openDelim)}</mo>` : '';
      const closeXml = closeDelim ? `<mo stretchy="true">${esc(closeDelim)}</mo>` : '';
      return { xml: `<mrow>${openXml}${inner}${closeXml}</mrow>`, isBigOp: false };
    }

    if (/^[bB]igg?[lr]?$/.test(cmd)) {
      const d = this.parseDelimiter();
      return { xml: d ? `<mo stretchy="true">${esc(d)}</mo>` : '', isBigOp: false };
    }

    if (['displaystyle', 'textstyle', 'small', 'large', 'scriptsize'].includes(cmd)) {
      return { xml: '', isBigOp: false };
    }

    if (cmd === 'begin') {
      const envName = this.parseRawGroupText();
      if (!Object.prototype.hasOwnProperty.call(ENV_DELIMS, envName)) {
        throw new Error(`Unsupported TeX environment "\\begin{${envName}}".`);
      }
      // Consume optional column spec for \begin{array}{ccc}
      if ((envName === 'array' || envName === 'alignat') && this.peek()?.type === '{') {
        this.parseRawGroupText();
      }
      const rows = [];
      let currentRow = [];
      while (this.pos < this.tokens.length) {
        const cur = this.peek();
        if (cur.type === 'cmd' && cur.value === 'end') {
          this.next();
          const endName = this.parseRawGroupText();
          if (endName !== envName) {
            throw new Error(`Mismatched TeX environment: \\begin{${envName}} closed by \\end{${endName}}.`);
          }
          break;
        }
        const cell = this.parseSequence((tk) =>
          tk.type === '&' || tk.type === 'cr' || (tk.type === 'cmd' && tk.value === 'end')
        );
        currentRow.push(`<mtd>${cell}</mtd>`);
        const sep = this.peek();
        if (sep && sep.type === '&') {
          this.next();
        } else if (sep && sep.type === 'cr') {
          this.next();
          rows.push(`<mtr>${currentRow.join('')}</mtr>`);
          currentRow = [];
        }
      }
      if (currentRow.length > 0) rows.push(`<mtr>${currentRow.join('')}</mtr>`);
      const table = `<mtable>${rows.join('')}</mtable>`;
      const [openDelim, closeDelim] = ENV_DELIMS[envName];
      const openXml = openDelim ? `<mo stretchy="true">${esc(openDelim)}</mo>` : '';
      const closeXml = closeDelim ? `<mo stretchy="true">${esc(closeDelim)}</mo>` : '';
      return { xml: `<mrow>${openXml}${table}${closeXml}</mrow>`, isBigOp: false };
    }

    throw new Error(`Unsupported TeX command "\\${cmd}".`);
  }
}

/**
 * Convert a TeX formula into MathML Core with <semantics> and <annotation encoding="application/x-tex">.
 */
export function texToMathML(tex, { display = false } = {}) {
  const raw = String(tex || '').trim();
  const tokens = tokenizeTex(raw);
  const parser = new TexParser(tokens, raw, display);
  const body = parser.parseSequence(() => false);
  if (parser.pos < tokens.length) {
    throw new Error(`Unexpected trailing token "${tokens[parser.pos].value}" in TeX expression.`);
  }
  const dispAttr = display ? ' display="block"' : '';
  return `<math xmlns="http://www.w3.org/1998/Math/MathML"${dispAttr}><semantics>${body}<annotation encoding="application/x-tex">${esc(raw)}</annotation></semantics></math>`;
}

const UNICODE_SUP = { '0': '⁰', '1': '¹', '2': '²', '3': '³', '4': '⁴', '5': '⁵', '6': '⁶', '7': '⁷', '8': '⁸', '9': '⁹', '+': '⁺', '-': '⁻', 'n': 'ⁿ', 'i': 'ⁱ' };
const UNICODE_SUB = { '0': '₀', '1': '₁', '2': '₂', '3': '₃', '4': '₄', '5': '₅', '6': '₆', '7': '₇', '8': '₈', '9': '₉', '+': '₊', '-': '₋', 'i': 'ᵢ', 'j': 'ⱼ', 'k': 'ₖ', 'n': 'ₙ', 'm': 'ₘ' };

/**
 * Convert TeX into clean readable Unicode text for search snippets & plain displays (G9).
 */
export function texToUnicodePlain(tex) {
  let s = String(tex || '').trim();
  if (!s) return '';

  // Handle common structural macros first
  s = s.replace(/\\(?:d|t)?frac\s*\{([^{}]+)\}\s*\{([^{}]+)\}/g, '($1)/($2)');
  s = s.replace(/\\(?:d|t)?binom\s*\{([^{}]+)\}\s*\{([^{}]+)\}/g, 'C($1,$2)');
  s = s.replace(/\\sqrt\s*\[([^\]]+)\]\s*\{([^{}]+)\}/g, '$1√($2)');
  s = s.replace(/\\sqrt\s*\{([^{}]+)\}/g, '√($1)');
  s = s.replace(/\\pmod\s*\{([^{}]+)\}/g, ' (mod $1)');
  s = s.replace(/\\(?:text|textrm|mbox|operatorname|mathrm|mathbf|mathit|mathsf|mathtt)\s*\{([^{}]+)\}/g, '$1');
  s = s.replace(/\\mathbb\s*\{([^{}]+)\}/g, (_, g) => Array.from(g).map((c) => BLACKBOARD[c] || c).join(''));
  s = s.replace(/\\mathcal\s*\{([^{}]+)\}/g, (_, g) => Array.from(g).map((c) => CALLIGRAPHIC[c] || c).join(''));
  s = s.replace(/\\(?:left|right|limits|nolimits|displaystyle|textstyle|bigl|bigr|Bigl|Bigr|big|Big|bigg|Bigg)\b/g, '');
  s = s.replace(/\\begin\{[^}]+\}|\\end\{[^}]+\}/g, ' ');
  s = s.replace(/\\\\/g, '; ');

  // Replace known TeX commands with Unicode symbols or names
  s = s.replace(/\\([a-zA-Z]+|[{}\|%&_$#,:;! ])/g, (_, cmd) => {
    if (GREEK_LOWER[cmd]) return GREEK_LOWER[cmd];
    if (GREEK_UPPER[cmd]) return GREEK_UPPER[cmd];
    if (SYMBOLS_MI[cmd]) return SYMBOLS_MI[cmd];
    if (SYMBOLS_MO[cmd]) return ` ${SYMBOLS_MO[cmd]} `;
    if (BIG_OPS[cmd]) return BIG_OPS[cmd];
    if (NAMED_FUNCS.has(cmd)) return `${cmd} `;
    if (SPACES[cmd]) return ' ';
    return '';
  });

  // Convert simple subscripts and superscripts to Unicode when all chars map cleanly
  s = s.replace(/_\{([^{}]+)\}|_([0-9a-zA-Z])/g, (_, grp, single) => {
    const v = grp ?? single;
    const mapped = Array.from(v).map((c) => UNICODE_SUB[c]);
    return mapped.every(Boolean) ? mapped.join('') : `_${v}`;
  });
  s = s.replace(/\^\{([^{}]+)\}|\^([0-9a-zA-Z+-])/g, (_, grp, single) => {
    const v = grp ?? single;
    const mapped = Array.from(v).map((c) => UNICODE_SUP[c]);
    return mapped.every(Boolean) ? mapped.join('') : `^${v}`;
  });

  // Clean stray braces & excessive whitespace
  s = s.replace(/[{}]/g, '').replace(/\s+/g, ' ').trim();
  s = s.replace(/\s+([,.)\]⌉⌋⟩])/g, '$1').replace(/([(\[⌈⌊⟨])\s+/g, '$1');
  return s;
}

/** The character for a plain symbol command such as "leq", or null. */
export function texSymbol(name) {
  return SYMBOLS_MO[name] || SYMBOLS_MI[name] || GREEK_LOWER[name] || GREEK_UPPER[name] || BIG_OPS[name] || (NAMED_FUNCS.has(name) ? name : null);
}
