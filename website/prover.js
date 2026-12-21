(() => {
  'use strict';
  const get = id => document.getElementById(id);
  const field = get('decimal'), error = get('problem');
  const el = (name, text) => {
    const node = document.createElement(name);
    node.textContent = text;
    return node;
  };
  const hex = num => num.toString(16).padStart(2, '0').toUpperCase();
  function render() {
    const value = field.value.trim();
    let n = Number(value);
    const valid = /^\d+$/.test(value) && n <= 4294967295;
    error.hidden = valid;
    field.setAttribute('aria-invalid', String(!valid));
    get('bits').replaceChildren();
    get('calculation').replaceChildren();
    get('result').textContent = '—';
    if (!valid) return;
    const bytes = [], parts = [];
    do {
      const digit = n % 128;
      n = Math.floor(n / 128);
      const byte = digit + (n > 0 ? 128 : 0);
      bytes.push(hex(byte));
      parts.push((n ? digit + ' + 128 = ' : '') + byte + ' (' + hex(byte) + ')');
      const box = el('div', '');
      for (const bit of byte.toString(2).padStart(8, '0')) box.append(el('span', bit));
      if (n) box.className = 'more';
      get('bits').append(box);
    } while (n);
    get('result').textContent = bytes.join(' ');
    const x = Number(value);
    const explanation = x < 128 ? x + ' fits in seven bits.' :
      x + ' = ' + Math.floor(x / 128) + ' × 128 + ' + (x % 128);
    get('calculation').append(el('p', explanation), el('p', parts.join(' · ')));
  }
  field.disabled = false;
  field.addEventListener('input', render);
  get('presets').hidden = false;
  for (const b of get('presets').querySelectorAll('button')) {
    b.addEventListener('click', () => {
      field.value = b.textContent;
      render();
    });
  }
  render();
  const groups = [...get('journal').querySelectorAll('details')];
  const all = get('expand');
  const open = () => groups.every(group => group.open);
  const update = () => { all.textContent = open() ? 'Collapse all' : 'Expand all'; };
  all.hidden = false;
  all.addEventListener('click', () => {
    const target = !open();
    groups.forEach(group => { group.open = target; });
    update();
  });
  groups.forEach(group => group.addEventListener('toggle', update));
  let saved;
  window.addEventListener('beforeprint', () => {
    saved = groups.map(group => group.open);
    groups.forEach(group => { group.open = true; });
  });
  window.addEventListener('afterprint', () => {
    if (saved) groups.forEach((group, index) => { group.open = saved[index]; });
  });
})();
