'use strict';
/*
 * App shell shared by every editor tab.
 *
 * A module's script registers itself with:
 *
 *   App.register({
 *     id: 'wild',                       // its folder name in tools/editor/modules
 *     async init(root) { ... },         // build the UI inside `root` (called once, first time it's shown)
 *     show() { ... },                   // optional: called each time its tab is opened
 *     isDirty() { return bool },        // has unsaved changes
 *     async save() { return true/false } // save via App.api(id, 'save', data); return false to stop
 *   });
 *
 * Helpers: App.api, App.markDirty, App.setStatus, App.errorsHtml, App.common (maps, species, types),
 * App.mapLabels,
 * App.speciesLabel, App.parseSpecies, App.typesHtml, App.mapName, App.titleCase, App.esc,
 * App.keepFocus(renderFn, root), App.goTo(moduleId).
 */
const App = (() => {
  const defs = {}, state = {};
  let modules = [], active = null;
  const $ = id => document.getElementById(id);

  const TYPE_COLOR = { Normal: '#9a9a6a', Fighting: '#b0302a', Flying: '#8f7ad6', Poison: '#9040a0', Ground: '#c9a850', Rock: '#a8903a', Bug: '#98a820', Ghost: '#6a5890', Steel: '#9a9ab8', '???': '#6a9a90', Fire: '#e07a30', Water: '#5a80e0', Grass: '#68b040', Electric: '#d4b020', Psychic: '#e85080', Ice: '#80c8c8', Dragon: '#6a38e8', Dark: '#6a5848', Fairy: '#e898e8' };

  const App = {
    common: null,
    speciesById: {},
    speciesByLabel: {},
    mapLabels: {},
    TYPE_COLOR,

    register(def) { defs[def.id] = def; },

    async api(moduleId, path, body) {
      const url = moduleId ? `/api/${moduleId}/${path}` : `/api/${path}`;
      const res = await fetch(url, body === undefined ? {} : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
      let json = {};
      try { json = await res.json(); } catch (e) { /* empty body */ }
      return { ok: res.ok, status: res.status, body: json };
    },

    // ---- names and formatting ----
    esc(s) { return String(s).replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c])); },
    titleCase(s) { return s.toLowerCase().split('_').filter(Boolean).map(w => /^b?\d+f$/.test(w) ? w.toUpperCase() : w[0].toUpperCase() + w.slice(1)).join(' '); },
    speciesLabel(id) { return id ? App.titleCase(id.replace(/^SPECIES_/, '')) : ''; },
    mapName(id) { return App.mapLabels[id] || App.titleCase(id.replace(/^MAP_/, '')); },
    parseSpecies(text) { return App.speciesByLabel[String(text).trim().toLowerCase().replace(/\s+/g, ' ')] || ''; },
    // 'SPECIES_RATTATA_ALOLA' -> 'Alolan Rattata', the way the games name regional forms; '' if not one
    regionalName(id) {
      const m = /^SPECIES_(\w+?)_(ALOLA|GALAR|HISUI|PALDEA)(_\w+)?$/.exec(id);
      if (!m) return '';
      const adj = { ALOLA: 'Alolan', GALAR: 'Galarian', HISUI: 'Hisuian', PALDEA: 'Paldean' }[m[2]];
      return [adj, App.titleCase(m[1]), m[3] ? App.titleCase(m[3].slice(1)) : ''].filter(Boolean).join(' ');
    },
    typesHtml(id) {
      const sp = App.speciesById[id];
      if (!sp || !sp.types.length) return '';
      return '<span class="types">' + sp.types.map(t => `<span class="type" style="background:${TYPE_COLOR[t] || '#888'}">${t}</span>`).join('') + '</span>';
    },
    errorsHtml(errors) {
      return '<div class="errors">Not saved:<ul>' + errors.slice(0, 25).map(e => `<li>${App.esc(e)}</li>`).join('') +
        (errors.length > 25 ? `<li>…and ${errors.length - 25} more</li>` : '') + '</ul></div>';
    },

    // Re-render without losing the focused input: elements carry data-key="something unique".
    keepFocus(renderFn, root = document) {
      const a = document.activeElement, key = a && a.dataset && a.dataset.key;
      renderFn();
      if (key) {
        const el = root.querySelector(`[data-key="${CSS.escape(key)}"]`);
        if (el) { el.focus(); if (el.select) el.select(); }
      }
    },

    // ---- status and saving ----
    setStatus(text, cls) { const s = $('status'); s.textContent = text; s.className = cls || ''; },
    markDirty() { refreshDirty(); App.setStatus('Unsaved changes'); },
    goTo(moduleId) { location.hash = moduleId; },
  };

  function anyDirty() { return modules.some(m => defs[m.id] && state[m.id] && defs[m.id].isDirty()); }
  function refreshDirty() {
    $('saveBtn').disabled = !anyDirty();
    for (const m of modules) {
      const dot = document.querySelector(`#tabs a[data-id="${m.id}"] .dirtyDot`);
      if (dot) dot.textContent = defs[m.id] && state[m.id] && defs[m.id].isDirty() ? '●' : '';
    }
  }

  async function saveAll() {
    App.setStatus('Saving…');
    for (const m of modules) {
      const def = defs[m.id];
      if (!def || !state[m.id] || !def.isDirty()) continue;
      let ok = false;
      try { ok = await def.save(); } catch (e) { ok = false; }
      if (!ok) { refreshDirty(); App.setStatus(`${m.title} not saved: see the problems listed`, 'error'); App.goTo(m.id); return; }
    }
    refreshDirty();
    App.setStatus('Saved. Rebuild with make firered to try it.', 'ok');
  }

  function renderSpeciesList() {
    const all = $('showAllSpecies').checked;
    // Some browsers (e.g. Firefox) show only the option's text, so the name must be in it too.
    // The regional name ('Alolan Rattata') is in the text too, so typing either finds it.
    $('speciesList').innerHTML = App.common.species.filter(s => all || s.vanilla)
      .map(s => {
        const label = App.speciesLabel(s.id), alt = App.regionalName(s.id);
        const text = label + (alt ? ' / ' + alt : '') + (s.types.length ? ' (' + s.types.join(' / ') + ')' : '');
        return `<option value="${App.esc(label)}">${App.esc(text)}</option>`;
      }).join('');
  }

  function loadAsset(tag, attrs) {
    return new Promise((resolve, reject) => {
      const el = document.createElement(tag);
      Object.assign(el, attrs);
      el.onload = resolve; el.onerror = () => reject(new Error('Could not load ' + (attrs.src || attrs.href)));
      document.head.appendChild(el);
    });
  }

  async function showModule(id) {
    const m = modules.find(x => x.id === id) || modules[0];
    if (!m) return;
    active = m.id;
    document.querySelectorAll('#tabs a').forEach(a => a.classList.toggle('sel', a.dataset.id === m.id));
    document.querySelectorAll('.module').forEach(s => s.classList.toggle('active', s.dataset.module === m.id));
    const root = document.querySelector(`.module[data-module="${m.id}"]`), def = defs[m.id];
    if (!def) { root.innerHTML = `<div class="moduleError">${App.esc(m.title)} didn't register itself (check its .js file).</div>`; return; }
    try {
      if (!state[m.id]) { state[m.id] = 'loading'; await def.init(root); state[m.id] = 'ready'; }
      if (def.show) def.show();
    } catch (e) {
      root.innerHTML = `<div class="moduleError">${App.esc(m.title)} failed to load: ${App.esc(e.message || e)}</div>`;
    }
    refreshDirty();
  }

  async function start() {
    const [mods, common] = await Promise.all([App.api(null, 'modules'), App.api(null, 'common')]);
    modules = mods.body; App.common = common.body;
    for (const m of App.common.maps) App.mapLabels[m.id] = m.label;
    for (const s of App.common.species) {
      App.speciesById[s.id] = s;
      App.speciesByLabel[App.speciesLabel(s.id).toLowerCase()] = s.id;
      const alt = App.regionalName(s.id);
      if (alt && !App.speciesByLabel[alt.toLowerCase()]) App.speciesByLabel[alt.toLowerCase()] = s.id;
    }
    // Show every species and form unless the user has turned it off; remembered between visits.
    $('showAllSpecies').checked = localStorage.getItem('editor.showAllSpecies') !== '0';
    renderSpeciesList();
    $('showAllSpecies').addEventListener('change', () => {
      localStorage.setItem('editor.showAllSpecies', $('showAllSpecies').checked ? '1' : '0');
      renderSpeciesList();
    });

    $('tabs').innerHTML = modules.map(m => `<a href="#${m.id}" data-id="${m.id}">${App.esc(m.title)}<span class="dirtyDot"></span></a>`).join('');
    $('modules').innerHTML = modules.map(m => `<section class="module" data-module="${m.id}"></section>`).join('');
    for (const m of modules) {
      for (const href of m.styles) await loadAsset('link', { rel: 'stylesheet', href });
      for (const src of m.scripts) await loadAsset('script', { src });
    }

    $('saveBtn').addEventListener('click', saveAll);
    document.addEventListener('keydown', e => { if ((e.ctrlKey || e.metaKey) && e.key === 's') { e.preventDefault(); if (anyDirty()) saveAll(); } });
    window.addEventListener('beforeunload', e => { if (anyDirty()) { e.preventDefault(); e.returnValue = ''; } });
    window.addEventListener('hashchange', () => showModule(location.hash.slice(1)));
    App.setStatus('All changes saved');
    await showModule(location.hash.slice(1));
  }

  window.addEventListener('DOMContentLoaded', () => start().catch(e => App.setStatus('Failed to load: ' + e.message, 'error')));
  return App;
})();
