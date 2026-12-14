'use strict';
// Template for a new editor tab. Rename this file and change 'template' to the module's folder name.
(() => {
  let root, data, dirty = false;

  function render() {
    App.keepFocus(() => {
      root.innerHTML = `<div style="padding:16px"><div class="card">
        <pre>${App.esc(JSON.stringify(data, null, 2))}</pre>
      </div></div>`;
    }, root);
  }

  App.register({
    id: 'template',
    async init(el) {
      root = el;
      const res = await App.api('template', 'data');
      if (!res.ok) throw new Error((res.body.errors || ['Could not load']).join('; '));
      data = res.body;
      // Listen on root for 'change' / 'click', update `data`, then: dirty = true; App.markDirty(); render();
    },
    show: render,
    isDirty: () => dirty,
    async save() {
      const res = await App.api('template', 'save', data);
      if (res.ok) dirty = false; else root.insertAdjacentHTML('afterbegin', App.errorsHtml(res.body.errors || ['Unknown error']));
      return res.ok;
    },
  });
})();
