/**
 * Prepares statement HTML for the translator. Formulas, numbers, code, sample strings and variable names
 * must come back exactly as written, so each of them travels as a short marker and is put back afterwards.
 */
const PUA = 0xE000;
const P = '[\\uE000-\\uF8FF]';
const OPERATOR = '(?:<=|>=|==|!=|&&|\\|\\||->|\\.\\.\\.?|[<>=≤≥≠+\\-−*×·/^%|&…∈⊕→∙⋅]|mod(?= ))';
const INLINE = new Set('b strong i em u s span font small big tt a sub sup math code img var'.split(' '));

// A line break inside a sentence: the next line starts small, or this line is long and has no end mark.
const WRAPPED_LINE = /((?:[a-z,]|[^<>\n]{55}[^<>\n.!?:;]))\s*<br>(?=\s*[a-z(]|(?<=[^<>\n]{55}[^<>\n.!?:;]\s*<br>)\s*[A-Za-z])/g;

const escapeHtml = (s) => s.replaceAll('&', '&amp;').replaceAll('<', '&lt;').replaceAll('>', '&gt;').replaceAll('"', '&quot;');
const unescapeHtml = (s) => s.replace(/&lt;/g, '<').replace(/&gt;/g, '>').replace(/&quot;/g, '"').replace(/&nbsp;/g, ' ')
  .replace(/&#(\d+);/g, (_, n) => String.fromCodePoint(Number(n))).replace(/&#x([0-9a-f]+);/gi, (_, n) => String.fromCodePoint(parseInt(n, 16))).replace(/&amp;/g, '&');

/** Splits HTML into pieces: { html } stays as it is, { text } is one run of words with its inline tags. */
export function splitHtml(html) {
  const pieces = [];
  let run = '';
  const lines = html.replace(WRAPPED_LINE, '$1 ');
  const flush = () => { if (run) pieces.push({ text: run }); run = ''; };
  const token = /<(pre|math|code|script|style)\b[^>]*>[\s\S]*?<\/\1>|<!--[\s\S]*?-->|<\/?([a-z][a-z0-9]*)\b[^>]*>|[^<]+|</gi;
  for (const [part, whole, tag] of lines.matchAll(token)) {
    const name = (whole || tag || '').toLowerCase();
    if (!name || name === 'math' || name === 'code' || (INLINE.has(name) && !/ class="pill/.test(part))) run += part;
    else { flush(); pieces.push({ html: part }); }
  }
  flush();
  return pieces;
}

/** Turns one run into plain words plus markers. `from` is the language of the run. */
export function protect(run, { from = 'en' } = {}) {
  const kept = [];
  const keep = (html) => { kept.push(html); return String.fromCharCode(PUA + kept.length - 1); };
  // Kept pieces are HTML. Text that joins a formula later is escaped then.
  let s = run
    .replace(/<(math|code|a)\b[^>]*>[\s\S]*?<\/\1>|<img\b[^>]*>|<span class="math[^>]*>[\s\S]*?<\/span>/gi, keep)
    .replace(/<(?!\/?su[bp]\b)[^>]*>/gi, '')
    .replace(new RegExp(`(?:[A-Za-z0-9]+|\\)|${P})?(?:\\s?<(su[bp])\\b[^>]*>(?:(?!<\\/?su[bp])[\\s\\S])*<\\/\\1>)+`, 'gi'), keep);
  s = unescapeHtml(s.replace(/<[^>]*>/g, '')).replace(/\s+/g, ' ').replace(/\be\.g\.,?/g, 'for example').replace(/\bi\.e\.,?/g, 'that is');

  const put = (re, test = () => true) => { s = s.replace(re, (all, ...rest) => (test(all, rest.at(-2), rest.at(-1)) ? keep(escapeHtml(all)) : all)); };
  put(/"[^"]{1,60}"|“[^”]{1,60}”|(?<![\p{L}\d])'[^'\s]{1,30}'(?![\p{L}\d])/gu);
  put(/(?<![\w])(?:[A-Za-z0-9]|\d+)-(?:th|st|nd|rd)\b/g);
  if (!LATIN.has(from)) put(/(?<![\w])[A-Za-z]\w*/g); // In Japanese or Russian text every Latin word is a name.
  // Names from code: nums[i], s.length, isValid, max_sum, x1.
  put(/(?<![\w])(?:[A-Za-z]\w*(?:\.[a-z]\w*)+|[a-z]+[A-Z]\w*|\w*[A-Za-z]\w*_\w+|_\w+|[A-Za-z]{1,3}\d+\w*)(?:\(\))?(?![\w])/g);
  put(/(?<![\w'’])[A-Za-z]\w*(?=\s*=[^=])/g);
  // A short limit such as "0 ≤ start < end ≤ 10" is all names.
  if ((s.match(/[A-Za-z]{2,}/g) || []).length <= 3) put(/(?<![\w'’])[A-Za-z]\w*(?=(?:\s*,\s*[A-Za-z]\w*)*\s*(?:<=?|>=?|≤|≥|≠))|(?<=(?:<=?|>=?|≤|≥|≠)\s*)[A-Za-z]\w*/g);
  put(/(?<![\w])\d+(?:[.,]\d+)*(?![\w])/g);
  // Words a program must print, unless the whole line is a title in capitals.
  if (/[a-z]/.test(s)) put(/(?<![\w])[A-Z]{2,}(?![\w])/g);
  put(/(?<=[a-z,;:] )(?:Yes|No)(?![\w])/g);
  // Other languages have more words of one letter: "y", "e", "o", "w", "z", "k".
  if (from !== 'en') put(new RegExp(`(?<![\\p{L}\\d'’])(?:[b-df-hjl-np-rtxB-DF-HJ-NP-TVX]|[A-Za-z](?=\\s*(?:[;)\\]]|$|${OPERATOR})))(?![\\p{L}\\d'’])`, 'gu'));
  else put(/(?<![\w'’])[b-zB-HJ-Z](?![\w'’])/g);
  // "a", "A" and "I" are words, except where a word cannot stand.
  if (from === 'en') put(new RegExp(`(?<![\\w'’])[aAI](?=\\s*(?:[,.;:)\\]]|$|${OPERATOR}|(?:and|or|of|is|are|be|has|such|where|from|with|contains)\\b))`, 'g'));

  // Joins neighbours into whole formulas: "1 ≤ i ≤ N", "(i, j)", "P1, ..., PN".
  const rules = [
    new RegExp(`${P}\\s*${OPERATOR}\\s*${P}`, 'g'),
    new RegExp(`${P}\\s*,\\s*(?:\\.\\.\\.|…)\\s*,?\\s*${P}`, 'g'),
    new RegExp(`(?:\\(|\\[|\\{|\\|)\\s*${P}(?:\\s*[,;:]?\\s*${P})*(?:\\s*,?\\s*(?:\\.\\.\\.|…))?\\s*(?:\\)|\\]|\\}|\\|)`, 'g'),
    new RegExp(`${P}${P}+`, 'g'),
    new RegExp(`(?<![\\w'’])[A-Za-z]\\w*(?=(${P}))\\1`, 'g'), // nums[i], gcd(a, b)
    new RegExp(`(?<=^|[\\s(\\[,=])[-−+±~¬!]${P}`, 'g'),
    new RegExp(`${P}[!%°$]`, 'g')
  ];
  for (let before = null; before !== s;) {
    before = s;
    for (const re of rules) s = s.replace(re, (all) => keep(escapeHtml(all)));
  }
  return { text: s, kept };
}

const restoreKept = (html, kept) => {
  let out = html;
  while (/[\uE000-\uF8FF]/.test(out)) out = out.replace(/[\uE000-\uF8FF]/g, (c) => kept[c.charCodeAt(0) - PUA] ?? '');
  return out;
};

// The translator copies a name such as X3 and a number such as 7303. Which one reads better depends on the sentence.
const NAME = (i) => `X${i + 1}`;
const NUMBER = (i) => String(7301 + i);
const NOT_A_NOUN = /^(?:is|was|has|as|this|does|its|consists|denotes|represents|contains|means|equals|satisfies|exists|always|plus|minus|times)$/;
const STYLES = [
  (i, html, after) => {
    const noun = after.match(/^ ([a-z]+s)\b/)?.[1];
    return /^\d+$/.test(html) || (noun && !NOT_A_NOUN.test(noun)) ? NUMBER(i) : NAME(i);
  },
  NAME,
  NUMBER
];

// Some languages write "three weeks" with a digit. A new number is right only when the English has its word.
const NUMBER_WORDS = [[1, /\b(?:an?|one|first|once|single|(?:hundred|thousand|million|billion)(?:th)?)\b/i], [2, /\b(?:two|second|twice|both|pairs?|double)\b/i],
  [3, /\b(?:three|third|thrice|triple)\b/i], [4, /\bfour(?:th)?\b/i], [5, /\b(?:five|fifth)\b/i], [6, /\bsix(?:th)?\b/i], [7, /\bseven(?:th)?\b/i],
  [8, /\beighth?\b/i], [9, /\b(?:nine|ninth)\b/i], [10, /\bten(?:th)?\b/i], [100, /\bhundred(?:th)?\b/i], [1000, /\bthousand(?:th)?\b/i]];
const strayNumber = (out, english) => (out.match(/\d+/g) || []).some((n) => !NUMBER_WORDS.some(([value, word]) => String(value) === n && word.test(english)));

/** Keeps a formula in reading order inside a right-to-left sentence. */
export const leftToRight = (html) => `<bdi dir="ltr">${html}</bdi>`;

/** The attempts for one run, best first. Each has the text to translate and a function that checks and restores the answer. */
export function attempts({ text, kept }, { rtl = false, from = 'en' } = {}) {
  return STYLES.map((style) => {
    const marks = [];
    const source = text.replace(/[\uE000-\uF8FF]/g, (c, at) => {
      const mark = style(marks.length, restoreKept(c, kept), text.slice(at + 1));
      marks.push([mark, c]);
      return mark;
    });
    // A lone "Input" could mean many things. With a colon it reads as a label.
    const label = marks.length === 0 && /^\s*[\p{L} ]{1,30}\s*$/u.test(source);
    return {
      source: label ? `${source.trim()}:` : source,
      /** HTML with everything put back, or null when a marker was lost, repeated or changed. */
      restore(answer) {
        let out = label ? answer.replace(/\s*[:：]\s*$/, '') : answer;
        for (const [mark, c] of marks) {
          const parts = out.split(new RegExp(`(?<![A-Za-z\\d])${mark}(?!\\d)`));
          if (parts.length !== 2) return null;
          out = parts.join(c);
        }
        if (from === 'en' && strayNumber(out, text)) return null;
        if (from !== 'en') out = out.replace(/([\uE000-\uF8FF])\s?(?:st|nd|rd|th)\b/g, (_, c) => c + ordinal(restoreKept(c, kept)));
        out = escapeHtml(out);
        return restoreKept(rtl ? out.replace(/[\uE000-\uF8FF]/g, leftToRight) : out, kept);
      }
    };
  });
}

/** True when a run holds words, not only formulas. */
export const hasWords = ({ text }) => /\p{L}{2,}/u.test(text);

/** A quick test for English: plain letters and its most common words. */
export function looksEnglish(html) {
  const text = html.replace(/<(pre|code|math)\b[\s\S]*?<\/\1>|<[^>]*>/gi, ' ');
  const letters = text.match(/\p{L}/gu)?.length || 0;
  const words = text.toLowerCase().match(/[a-z]+/g) || [];
  const common = words.filter((w) => /^(?:the|of|and|is|to|in|a|for|with|that|are|you|each|number)$/.test(w)).length;
  return letters > 0 && (text.match(/[a-z]/gi)?.length || 0) / letters > 0.9 && common / words.length > 0.08;
}

const JAPANESE_LABELS = [[/^問題(?:文)?$/, 'Problem Statement'], [/^制約$/, 'Constraints'], [/^入力$/, 'Input'], [/^出力$/, 'Output'], [/^入出力$/, 'Input and Output'],
  [/^(?:小課題|部分点)(?:・得点)?$/, 'Subtasks'], [/^入力例\s*(\d*)$/, 'Sample Input $1'], [/^出力例\s*(\d*)$/, 'Sample Output $1'], [/^配点\s*[：:]\s*(.+?)\s*点$/, 'Score: $1 points']];

/**
 * Contest Japanese has fixed words that a general translator gets wrong: 辺 is an edge in a graph and a side in a shape.
 * The fixed labels come back in English, the rest gets words that the translator knows.
 */
export function prepareJapanese(pieces) {
  const all = pieces.map((p) => p.text || '').join(' ');
  const graph = /グラフ|木|頂点/.test(all) && !/角形|方形/.test(all);
  for (const piece of pieces) {
    if (!piece.text) continue;
    const label = JAPANESE_LABELS.find(([re]) => re.test(piece.text.trim()));
    if (label) { piece.html = piece.text.trim().replace(...label).trim(); piece.text = ''; continue; }
    piece.text = piece.text.replace(/（/g, ' (').replace(/）/g, ') ').replace(/：/g, ': ').replace(/点\s*\)/g, ' points)').replace(/小課題/g, 'サブタスク');
    if (graph) piece.text = piece.text.replace(/本(?=の辺|\s*選)/g, '個').replace(/何本/g, '何個').replace(/辺/g, 'エッジ');
  }
}

const ordinal = (html) => (!/^\d+$/.test(html = html.replace(/<[^>]*>/g, '')) ? '-th' : /1[1-3]$/.test(html) ? 'th' : { 1: 'st', 2: 'nd', 3: 'rd' }[html.at(-1)] || 'th');

/** Words that fill sentences in each language with Latin letters, and that contest statements use. */
const COMMON_WORDS = Object.entries({
  en: 'the of and is to in a for with that are you each number given if it be not from by an can output input print integer has this at most on as',
  af: 'die van en is nie het vir wat om jy sal word met een moet daar hierdie elke getal gegee',
  az: 've bu bir üçün ilə olan verilir ədəd edin tam sayı hər ki hansı ən çox əgər daxil',
  ca: 'el la els les de que i amb per una és són cada nombre amb aquest si del al enter donat no hi ha',
  cs: 'je se na že pro jsou číslo které každý nebo jako který vstup výstup počet celé řádek pokud této jeho',
  da: 'er og at det en af på med til der den for ikke hvert tal givet hvis skal du som kan et',
  de: 'der die das und ist ein eine zu mit von den für sie nicht jede zahl gegeben wenn dass werden auf sind aus eingabe ausgabe',
  es: 'el la los las de que y en un una es con por para se cada número dado si no entero del al son salida entrada',
  et: 'ja on ei et kui mis see ning iga arv antud selle või kes oma tuleb täisarv sisend väljund mitu',
  eu: 'eta da bat ez dira zenbaki du dituen bakoitza bada edo hau osoko lerro sarrera irteera dago izan',
  fi: 'ja on ei että jos joka kun ovat se tai luku annettu jokainen kuinka monta syöte tuloste kokonaisluku rivi sen',
  fr: 'le la les de des et est un une que pour dans vous qui chaque nombre avec sur par si pas du au entier sont donné',
  gl: 'o a os as de que e en un unha é con por para se cada número dado non enteiro do da son saída entrada na',
  hr: 'je i u se na da su za koji broj od svaki ako sa ili ne po to može brojeva prvi red kako ulaz izlaz',
  hu: 'a az és egy hogy nem van minden szám ha meg adott kell vagy ki melyik bemenet kimenet sor egész számot',
  id: 'yang dan di dengan untuk adalah dari ini pada setiap bilangan jika tidak sebuah diberikan ke akan dapat bulat baris',
  is: 'og er að sem í á ekki það með til fyrir hver tala ef gefin þú eru um eða heiltala línu inniheldur við einn',
  it: 'il la di che e un una è per con i le in si ogni numero del dato se non sono della da gli intero nel',
  lt: 'ir yra kad su iš kaip į tai kiekvienas skaičius jei ar duota bei nuo sveikasis eilutėje kiek pradiniai jo',
  lv: 'un ir ar no kas ka uz katrs skaitlis ja vai dots par tas naturāls rindā cik to ievaddati lai',
  nb: 'er og at det en av på med til som den for ikke hvert tall gitt hvis skal du kan et hver linje',
  nl: 'de het een van en is in dat te op met voor niet elk getal gegeven als je zijn er wordt aan bij invoer uitvoer',
  pl: 'jest i w na że się z do są dla każdy liczba oraz nie który to od dane wiersz liczb jeśli wyjście wejście które',
  pt: 'o a os as de que e em um uma é com por para se cada número dado não inteiro do da são saída entrada no na',
  ro: 'și în de cu este un o care la pe din nu fiecare număr dacă se pentru sunt dat să cel sau întreg numere',
  sk: 'je sa na že pre sú číslo ktoré každý alebo ako ktorý vstup výstup počet celé riadok ak tejto jeho',
  sl: 'je in na da so za ki se število vsak ali ne če kot vhod izhod vrstica celo lahko tem iz pri',
  sq: 'është dhe në një të që me për nga nuk çdo numër jepet nëse ose janë kjo do numri plotë',
  sv: 'är och att det en av på med till som den för inte varje tal givet om ska du kan ett rad de heltal',
  tl: 'ang ng sa mga na at ay isang bawat kung hindi ito para bilang may ibinigay o ka',
  tr: 've bir bu için ile olan verilen sayı her eğer tam ne kadar en çok değil olarak satırda çıktı girdi sayısı',
  vi: 'và của là các một có cho trong được không với số những mỗi dòng nguyên nếu bạn để từ hãy ra'
}).map(([language, words]) => [language, new Set(words.split(' '))]);
export const LATIN = new Set(COMMON_WORDS.map(([language]) => language));

/** Other scripts: which letters, and how to tell apart the languages that share them. */
const SCRIPTS = [
  [/[\u3040-\u30ff\u3400-\u9fff]/g, (has) => (has(/[\u3040-\u30ff]/g) > has(/[\u3400-\u9fff]/g) / 20 ? 'ja' : has(/[這個們為從與數對這邊點請給樹會將]/g) > has(/[这个们为从与数对边点请给树会将]/g) ? 'zh-Hant' : 'zh-Hans')],
  [/[\uac00-\ud7af]/g, () => 'ko'],
  [/[\u0400-\u04ff]/g, (has, all) => (has(/ў/gi) > all / 200 ? 'be' : has(/[іїєґ]/gi) > all / 100 ? 'uk' : has(/[јљњћђџ]/gi) > all / 100 ? 'sr' : !has(/[ыэ]/gi) && (all > 60 || has(/ъ/gi) > 1) ? 'bg' : 'ru')],
  [/[\u0600-\u06ff]/g, (has, all) => (has(/[ەېۇۆ]/g) > all / 100 ? 'ug' : has(/[ٹڈڑںے]/g) > all / 100 ? 'ur' : has(/[پچژگکی]/g) > all / 50 ? 'fa' : 'ar')],
  [/[\u0900-\u097f]/g, (has) => (has(/ळ|आहे/g) ? 'mr' : 'hi')],
  [/[\u0980-\u09ff]/g, () => 'bn'], [/[\u0a80-\u0aff]/g, () => 'gu'], [/[\u0b80-\u0bff]/g, () => 'ta'], [/[\u0c00-\u0c7f]/g, () => 'te'],
  [/[\u0c80-\u0cff]/g, () => 'kn'], [/[\u0d00-\u0d7f]/g, () => 'ml'], [/[\u0e00-\u0e7f]/g, () => 'th'], [/[\u0370-\u03ff]/g, () => 'el'], [/[\u0590-\u05ff]/g, () => 'he']
];

/** The language a statement is written in, as a code of the translator, or null when it is unclear. */
export function languageOf(html) {
  const text = html.replace(/<(pre|code|math)\b[\s\S]*?<\/\1>|<(span|div) class="math[\s\S]*?<\/\2>|<[^>]*>|&\w+;|&#\w+;/gi, ' ');
  const has = (re) => text.match(re)?.length || 0;
  const letters = has(/\p{L}/gu);
  const [script, count] = SCRIPTS.map((s) => [s, has(s[0])]).reduce((a, b) => (b[1] > a[1] ? b : a));
  if (count >= 10 && count > 0.3 * letters) return script[1](has, count);
  const words = text.toLowerCase().match(/\p{L}+/gu) || [];
  const scores = COMMON_WORDS.map(([language, set]) => [language, words.filter((w) => set.has(w)).length]);
  const [best, hits] = scores.reduce((a, b) => (b[1] > a[1] ? b : a));
  // Formulas are full of single letters, which are words in Spanish or Italian. English wins a close call.
  if (hits < 1.5 * scores[0][1] && (scores[0][1] >= 5 || looksEnglish(html))) return 'en';
  return hits >= 3 && hits > 0.15 * words.length ? best : null;
}
