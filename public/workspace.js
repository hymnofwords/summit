// Practice working area: draggable dividers, code text size and full screen. Sizes are remembered on this computer.
const KEY = 'summit-workspace';
const START = { split: 48, code: 60, font: 13 };
// Smallest pixels before and after each divider.
const LEAST = { split: [260, 360], code: [90, 120] };
const clamp = (value, low, high) => Math.min(Math.max(value, low), Math.max(low, high));

function load() {
  let saved = {};
  try { saved = JSON.parse(localStorage.getItem(KEY)) || {}; } catch { /* unreadable sizes: use the normal ones */ }
  return Object.fromEntries(Object.entries(START).map(([key, normal]) => [key, Number.isFinite(saved[key]) ? saved[key] : normal]));
}

/** Handlers sit on the stage, so they keep working when the editor inside is drawn again. */
export function bindWorkspace(stage) {
  const size = load();
  const show = () => {
    for (const key of Object.keys(size)) stage.style.setProperty(`--${key}`, size[key]);
    for (const el of stage.querySelectorAll('[data-divider]')) el.setAttribute('aria-valuenow', Math.round(size[el.dataset.divider]));
  };
  const save = () => localStorage.setItem(KEY, JSON.stringify(size));

  /** Puts a divider at a share of its area, and leaves both sides usable. */
  const place = (divider, percent) => {
    const key = divider.dataset.divider;
    const area = divider.parentElement.getBoundingClientRect();
    const room = key === 'split' ? area.width - divider.offsetWidth : area.height - divider.offsetHeight;
    size[key] = clamp(percent, LEAST[key][0] / room * 100, 100 - LEAST[key][1] / room * 100);
    show();
  };

  stage.addEventListener('pointerdown', (e) => {
    const divider = e.target.closest('[data-divider]');
    if (!divider || e.button !== 0) return;
    e.preventDefault(); // no text selection, and the caret stays in the code
    const across = divider.dataset.divider === 'split';
    const area = divider.parentElement.getBoundingClientRect();
    const grip = across ? e.clientX - divider.getBoundingClientRect().left : e.clientY - divider.getBoundingClientRect().top;
    divider.setPointerCapture(e.pointerId);
    divider.classList.add('dragging');
    divider.onpointermove = (move) => place(divider, across
      ? (move.clientX - grip - area.left) / (area.width - divider.offsetWidth) * 100
      : (move.clientY - grip - area.top) / (area.height - divider.offsetHeight) * 100);
    divider.onlostpointercapture = () => {
      divider.onpointermove = divider.onlostpointercapture = null;
      divider.classList.remove('dragging');
      save();
    };
  });
  stage.addEventListener('dblclick', (e) => {
    const divider = e.target.closest('[data-divider]');
    if (!divider) return;
    place(divider, START[divider.dataset.divider]);
    save();
  });
  const setFull = (full) => {
    stage.classList.toggle('full', full);
    const button = stage.querySelector('#ide-btn-full');
    button.textContent = full ? 'Exit full screen' : 'Full screen';
    button.setAttribute('aria-pressed', full);
  };
  stage.addEventListener('keydown', (e) => {
    const divider = e.target.closest('[data-divider]');
    const step = divider && { split: { ArrowLeft: -2, ArrowRight: 2 }, code: { ArrowUp: -2, ArrowDown: 2 } }[divider.dataset.divider][e.key];
    if (step) {
      e.preventDefault();
      place(divider, size[divider.dataset.divider] + step);
      save();
    } else if (e.key === 'Escape' && stage.classList.contains('full')) setFull(false);
  });
  stage.addEventListener('click', (e) => {
    const button = e.target.closest('[data-font], #ide-btn-full');
    if (!button) return;
    if (button.id === 'ide-btn-full') return setFull(!stage.classList.contains('full'));
    size.font = clamp(size.font + Number(button.dataset.font), 10, 28);
    show();
    save();
  });
  show();
}
