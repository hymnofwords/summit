/**
 * Build-time C++20 syntax highlighter & region extractor (LEARN-ARCHITECTURE §6.6 & §7.3).
 * Produces <span class="tok-*"> with HTML escaping done on every token.
 */

const CPP_KEYWORDS = new Set([
  'alignas', 'alignof', 'and', 'and_eq', 'asm', 'auto', 'bitand', 'bitor', 'break',
  'case', 'catch', 'class', 'co_await', 'co_return', 'co_yield', 'compl', 'concept',
  'const', 'consteval', 'constexpr', 'constinit', 'const_cast', 'continue', 'decltype',
  'default', 'delete', 'do', 'dynamic_cast', 'else', 'enum', 'explicit', 'export',
  'extern', 'false', 'for', 'friend', 'goto', 'if', 'inline', 'mutable', 'namespace',
  'new', 'noexcept', 'not', 'not_eq', 'nullptr', 'operator', 'or', 'or_eq', 'private',
  'protected', 'public', 'register', 'reinterpret_cast', 'requires', 'return', 'sizeof',
  'static', 'static_assert', 'static_cast', 'struct', 'switch', 'template', 'this',
  'thread_local', 'throw', 'true', 'try', 'typedef', 'typeid', 'typename', 'union',
  'using', 'virtual', 'volatile', 'while', 'xor', 'xor_eq', 'override', 'final'
]);

const CPP_TYPES = new Set([
  'void', 'bool', 'char', 'char8_t', 'char16_t', 'char32_t', 'wchar_t',
  'short', 'int', 'long', 'signed', 'unsigned', 'float', 'double',
  'int8_t', 'int16_t', 'int32_t', 'int64_t', 'uint8_t', 'uint16_t', 'uint32_t', 'uint64_t',
  'size_t', 'ptrdiff_t', 'intptr_t', 'uintptr_t', '__int128', 'll', 'ull', 'ld', 'i64', 'u64',
  'string', 'string_view', 'vector', 'array', 'deque', 'list', 'forward_list',
  'set', 'multiset', 'unordered_set', 'map', 'multimap', 'unordered_map',
  'stack', 'queue', 'priority_queue', 'pair', 'tuple', 'bitset', 'optional', 'variant',
  'function', 'span', 'complex', 'valarray', 'mt19937', 'mt19937_64', 'ostream', 'istream'
]);

function escHtml(s) {
  return String(s ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#39;');
}

/**
 * Extract a named region (`// [region name]` ... `// [endregion]`) from a C++ file.
 * Strips region marker comment lines from full-file displays as well.
 */
export function extractCppRegion(source, regionName = null) {
  const lines = String(source || '').replace(/\r\n/g, '\n').split('\n');
  if (!regionName) {
    return lines
      .filter((ln) => !/^\s*\/\/\s*\[(region\s+\S+|endregion)\]\s*$/.test(ln))
      .join('\n')
      .trimEnd();
  }
  const startRe = new RegExp(`^\\s*\\/\\/\\s*\\[region\\s+${regionName.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')}\\]\\s*$`);
  const endRe = /^\s*\/\/\s*\[endregion\]\s*$/;

  let inside = false;
  let found = false;
  const out = [];
  for (const ln of lines) {
    if (!inside) {
      if (startRe.test(ln)) {
        inside = true;
        found = true;
      }
      continue;
    }
    if (endRe.test(ln)) {
      inside = false;
      break;
    }
    if (/^\s*\/\/\s*\[region\s+\S+\]\s*$/.test(ln)) continue;
    out.push(ln);
  }
  if (!found) {
    throw new Error(`Region "${regionName}" not found in C++ source.`);
  }
  if (inside) {
    throw new Error(`Region "${regionName}" is missing a closing // [endregion].`);
  }
  return out.join('\n').trimEnd();
}

/**
 * Highlight C++20 source code into HTML spans (`tok-kw`, `tok-type`, `tok-str`, `tok-chr`,
 * `tok-num`, `tok-com`, `tok-pp`, `tok-fn`, `tok-op`).
 */
export function highlightCpp(source) {
  const src = String(source || '').replace(/\r\n/g, '\n');
  const n = src.length;
  const out = [];
  let i = 0;

  const isIdentStart = (ch) => (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch === '_';
  const isIdentChar = (ch) => isIdentStart(ch) || (ch >= '0' && ch <= '9');
  const isDigit = (ch) => ch >= '0' && ch <= '9';

  while (i < n) {
    const ch = src[i];

    // Preprocessor directive at line start (ignoring leading spaces/tabs)
    if (ch === '#') {
      let lineStart = i;
      while (lineStart > 0 && (src[lineStart - 1] === ' ' || src[lineStart - 1] === '\t')) lineStart--;
      if (lineStart === 0 || src[lineStart - 1] === '\n') {
        let j = i;
        while (j < n) {
          if (src[j] === '\n') {
            if (j > 0 && src[j - 1] === '\\') { j++; continue; }
            break;
          }
          j++;
        }
        out.push(`<span class="tok-pp">${escHtml(src.slice(i, j))}</span>`);
        i = j;
        continue;
      }
    }

    // Line comment
    if (ch === '/' && src[i + 1] === '/') {
      let j = i + 2;
      while (j < n && src[j] !== '\n') j++;
      out.push(`<span class="tok-com">${escHtml(src.slice(i, j))}</span>`);
      i = j;
      continue;
    }

    // Block comment
    if (ch === '/' && src[i + 1] === '*') {
      let j = i + 2;
      while (j < n && !(src[j] === '*' && src[j + 1] === '/')) j++;
      j = Math.min(n, j + 2);
      out.push(`<span class="tok-com">${escHtml(src.slice(i, j))}</span>`);
      i = j;
      continue;
    }

    // String literal
    if (ch === '"') {
      let j = i + 1;
      while (j < n && src[j] !== '"') {
        if (src[j] === '\\' && j + 1 < n) j += 2;
        else j++;
      }
      j = Math.min(n, j + 1);
      out.push(`<span class="tok-str">${escHtml(src.slice(i, j))}</span>`);
      i = j;
      continue;
    }

    // Char literal
    if (ch === "'") {
      let j = i + 1;
      while (j < n && src[j] !== "'" && src[j] !== '\n') {
        if (src[j] === '\\' && j + 1 < n) j += 2;
        else j++;
      }
      if (j < n && src[j] === "'") j++;
      out.push(`<span class="tok-chr">${escHtml(src.slice(i, j))}</span>`);
      i = j;
      continue;
    }

    // Numeric literal (decimal, hex 0x, binary 0b, scientific, digit separators ', suffixes u/l/f)
    if (isDigit(ch) || (ch === '.' && i + 1 < n && isDigit(src[i + 1]))) {
      let j = i;
      if (ch === '0' && (src[j + 1] === 'x' || src[j + 1] === 'X' || src[j + 1] === 'b' || src[j + 1] === 'B')) {
        j += 2;
        while (j < n && /[0-9a-fA-F']/.test(src[j])) j++;
      } else {
        while (j < n && /[0-9']/.test(src[j])) j++;
        if (j < n && src[j] === '.') {
          j++;
          while (j < n && /[0-9']/.test(src[j])) j++;
        }
        if (j < n && (src[j] === 'e' || src[j] === 'E')) {
          j++;
          if (j < n && (src[j] === '+' || src[j] === '-')) j++;
          while (j < n && /[0-9']/.test(src[j])) j++;
        }
      }
      while (j < n && /[uUlLfF]/.test(src[j])) j++;
      out.push(`<span class="tok-num">${escHtml(src.slice(i, j))}</span>`);
      i = j;
      continue;
    }

    // Identifier / keyword / type / function call
    if (isIdentStart(ch)) {
      let j = i + 1;
      while (j < n && isIdentChar(src[j])) j++;
      const word = src.slice(i, j);

      // Look ahead past optional whitespace for '('
      let k = j;
      while (k < n && (src[k] === ' ' || src[k] === '\t')) k++;
      const followedByParen = src[k] === '(';

      if (CPP_KEYWORDS.has(word)) {
        out.push(`<span class="tok-kw">${escHtml(word)}</span>`);
      } else if (CPP_TYPES.has(word)) {
        out.push(`<span class="tok-type">${escHtml(word)}</span>`);
      } else if (followedByParen) {
        out.push(`<span class="tok-fn">${escHtml(word)}</span>`);
      } else {
        out.push(escHtml(word));
      }
      i = j;
      continue;
    }

    // Multi-char & single-char operators
    if ('+-*/%=!<>&|^~?:'.includes(ch)) {
      let j = i + 1;
      const two = src.slice(i, i + 2);
      const three = src.slice(i, i + 3);
      if (['<<=', '>>=', '<=>'].includes(three)) j = i + 3;
      else if (['==', '!=', '<=', '>=', '&&', '||', '++', '--', '<<', '>>', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '->', '::'].includes(two)) j = i + 2;
      out.push(`<span class="tok-op">${escHtml(src.slice(i, j))}</span>`);
      i = j;
      continue;
    }

    // Everything else (whitespace, braces, brackets, punctuation)
    out.push(escHtml(ch));
    i++;
  }

  return out.join('');
}
