/** Shows a region of a compiled C++ file of a Quant topic: {{code: lab/book.hpp region=fast}} */

import { existsSync, readFileSync } from 'node:fs';
import path from 'node:path';
import { extractCppRegion, highlightCpp } from './highlight-cpp.js';

export function quantCodeResolver(topicDir) {
  return (relPath, region) => {
    const full = path.resolve(topicDir, relPath);
    const rel = path.relative(topicDir, full);
    if (!rel || rel.startsWith('..') || path.isAbsolute(rel) || !/\.(cpp|hpp)$/.test(rel) || !existsSync(full)) {
      throw new Error(`Missing code include "${relPath}"`);
    }
    const snippet = extractCppRegion(readFileSync(full, 'utf8'), region);
    return {
      lineCount: snippet.split('\n').length,
      html: `<figure class="code-block"><figcaption>${path.basename(rel)}</figcaption><pre><code>${highlightCpp(snippet)}</code></pre></figure>`
    };
  };
}
