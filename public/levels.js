/* The Ladder levels as radio cards. Used by the opening screen, the Level page and new accounts. */

export function levelPicker(levels, selected, esc, name = 'level') {
  return `<div class="level-list" role="radiogroup" aria-label="Your level">
    ${levels.map((l) => `
      <label class="level-item">
        <input type="radio" name="${name}" value="${l.phase}" ${l.phase === selected ? 'checked' : ''}>
        <span class="level-step" aria-hidden="true">${l.phase}</span>
        <span class="level-text"><strong>${esc(l.name)}</strong><small>${esc(l.about)}</small><small>Starts on Day ${esc(l.startDay.toLocaleString())}</small></span>
      </label>`).join('')}
  </div>`;
}

export const pickedLevel = (root, name = 'level') => Number(root.querySelector(`input[name="${name}"]:checked`)?.value);
