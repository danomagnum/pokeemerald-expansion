'use strict';
// Trainers tab: the FRLG trainers in src/data/trainers_frlg.party, with gyms as groups.
(() => {
  let root, meta, data, dirty = false, saveErrors = [];
  let sel = { kind: 'trainer', i: -1 }, search = '';
  let groupBy = localStorage.getItem('trainers-groupBy') || 'location';   // 'location' or 'gym'   // kind: 'trainer' (index in data.trainers) or 'gym' (index)
  const $ = id => root.querySelector('#trainers-' + id);
  const { esc, speciesLabel, typesHtml, parseSpecies, speciesById } = App;
  const label = {}, byLabel = { item: {}, move: {} };
  let ids = new Set();

  // ---------- lookups ----------
  function buildLookups() {
    for (const [kind, list] of [['item', meta.items], ['move', meta.moves]]) {
      for (const it of list) {
        if (it.id.endsWith('_NONE')) continue;
        let l = it.name;
        if (byLabel[kind][l.toLowerCase()]) l += ` (${it.id})`;
        label[it.id] = l; byLabel[kind][l.toLowerCase()] = it.id;
      }
    }
    for (const list of [meta.classes, meta.pics, meta.music, meta.aiFlags]) for (const x of list) label[x.id] = x.name;
  }
  const lookup = (kind, text) => { const v = String(text).trim(); return v ? (byLabel[kind][v.toLowerCase()] || v) : ''; };
  const nice = id => (label[id] || id || '').replace(/ Frlg$/, '');
  const cap = s => s.toLowerCase().replace(/\b[a-z]/g, c => c.toUpperCase());
  const trainerTitle = t => `${nice(t.class)} ${cap(t.name)}`.trim() || t.id;
  const typeBadge = t => `<span class="type" style="background:${App.TYPE_COLOR[t] || '#888'}">${esc(t)}</span>`;
  const gymOf = t => data.gyms.find(g => g.name === t.gym);
  const isNone = t => /_NONE$/.test(t.id);

  // A Pokémon fits a gym when it shares the gym's type. Species with no type data can't be checked.
  function typeCheck(species, gymType) {
    if (!gymType || !species) return 'ok';
    const sp = speciesById[species];
    if (!sp || !sp.types.length) return 'unknown';
    return sp.types.includes(gymType) ? 'ok' : 'bad';
  }
  function problems(t) {
    const g = gymOf(t);
    return g ? t.party.filter(m => typeCheck(m.species, g.type) === 'bad').length : 0;
  }

  // ---------- sidebar ----------
  function matches(t, i) {
    if (!search) return true;
    const q = search.toLowerCase();
    if (/^#?\d+$/.test(q)) return String(i) === q.replace('#', '');
    return trainerTitle(t).toLowerCase().includes(q) || t.id.toLowerCase().includes(q) || (t.location || '').toLowerCase().includes(q) ||
      t.party.some(m => speciesLabel(m.species).toLowerCase().includes(q));
  }
  // Rematches are TRAINER_X_2, _3...: tell them apart from TRAINER_X. (Not grunts like TRAINER_TEAM_ROCKET_GRUNT_7.)
  const rematch = t => { const m = t.id.match(/^(.*)_(\d+)$/); return m && ids.has(m[1]) ? ` (rematch ${+m[2] - 1})` : ''; };
  function trainerRow(i) {
    const t = data.trainers[i], p = problems(t);
    const where = groupBy === 'location' && t.location !== t.area ? t.location.slice(t.area.length).trim() : '';
    return `<div class="trn${sel.kind === 'trainer' && sel.i === i ? ' sel' : ''}" data-i="${i}"><span class="num">${i}</span><span class="name">${esc(trainerTitle(t) + rematch(t))}${where ? ` <span class="where">${esc(where)}</span>` : ''}</span><span class="tags">${p ? `<span class="badMark" title="${p} Pokémon don't share the gym's type">⚠ ${p}</span> ` : ''}${t.party.length}</span></div>`;
  }
  function renderList() {
    root.querySelectorAll('[data-groupby]').forEach(b => b.classList.toggle('sel', b.dataset.groupby === groupBy));
    if (groupBy === 'location') return renderByLocation();
    const idx = data.trainers.map((t, i) => i);
    let html = '';
    data.gyms.forEach((g, gi) => {
      const ts = idx.filter(i => data.trainers[i].gym === g.name && matches(data.trainers[i], i));
      if (search && !ts.length) return;
      html += `<div class="grp${sel.kind === 'gym' && sel.i === gi ? ' sel' : ''}" data-gym="${gi}"><span class="name">${esc(g.name || 'Unnamed gym')}</span>${g.type ? typeBadge(g.type) : ''}</div>`;
      html += ts.map(trainerRow).join('');
    });
    const rest = idx.filter(i => !gymOf(data.trainers[i]) && !isNone(data.trainers[i]) && matches(data.trainers[i], i));
    html += `<div class="grp plain">Other trainers <span class="count">${rest.length}</span></div>` + rest.map(trainerRow).join('');
    $('list').innerHTML = html;
  }

  // Every map with trainers (floors and rooms of one place together), routes in number order.
  function renderByLocation() {
    const groups = new Map();
    data.trainers.forEach((t, i) => {
      if (isNone(t) || !matches(t, i)) return;
      const key = t.area || '';
      if (!groups.has(key)) groups.set(key, []);
      groups.get(key).push(i);
    });
    const keys = [...groups.keys()].sort((a, b) => !a - !b || a.localeCompare(b, undefined, { numeric: true }));
    let html = '';
    for (const key of keys) {
      const ts = groups.get(key);
      const base = i => { const m = data.trainers[i].id.match(/^(.*)_\d+$/); const j = m ? data.trainers.findIndex(t => t.id === m[1]) : -1; return j >= 0 ? j : i; };
      ts.sort((a, b) => data.trainers[a].location.localeCompare(data.trainers[b].location, undefined, { numeric: true }) || base(a) - base(b) || a - b);
      const bad = ts.reduce((n, i) => n + problems(data.trainers[i]), 0);
      html += `<div class="grp plain"><span class="name">${esc(key || 'Not battled on any map')}</span>${bad ? `<span class="badMark" title="Pokémon that don't share their gym's type">⚠ ${bad}</span>` : ''}<span class="count">${ts.length}</span></div>`;
      html += ts.map(trainerRow).join('');
    }
    $('list').innerHTML = html || '<p class="note" style="padding:10px">No matches</p>';
  }

  // ---------- main panel ----------
  function renderMain() {
    let html = saveErrors.length ? App.errorsHtml(saveErrors) : '';
    if (sel.kind === 'gym' && data.gyms[sel.i]) html += renderGym(data.gyms[sel.i], sel.i);
    else if (data.trainers[sel.i]) html += renderTrainer(data.trainers[sel.i]);
    else html += '<p class="note">Pick a trainer on the left, or search by name, class, constant, number or Pokémon.</p>';
    $('main').innerHTML = html;
  }

  function renderGym(g, gi) {
    const members = data.trainers.filter(t => t.gym === g.name);
    return `<div class="card"><h2>Gym</h2>
      <table><tr><td>Name</td><td><input value="${esc(g.name)}" data-act="gymName" data-key="gname" size="30"></td></tr>
      <tr><td>Type</td><td><select data-act="gymType" data-key="gtype"><option value="">No type rule</option>${App.common.types.map(t => `<option${t === g.type ? ' selected' : ''}>${t}</option>`).join('')}</select>
        <span class="note">Every Pokémon of this gym's trainers should share this type. Ones that don't are flagged.</span></td></tr></table>
      <p>${members.length} trainer${members.length === 1 ? '' : 's'}. Add a trainer from their own page with the Gym field.</p>
      <p class="note">Gyms are only an editor grouping (tools/editor/gyms_frlg.json); the game doesn't use them.</p>
      ${members.length ? '' : `<button class="danger" data-act="deleteGym" data-gym="${gi}">Delete this gym</button>`}</div>`;
  }

  function select(act, list, current, { blank } = {}) {
    const opts = list.map(x => `<option value="${x.id}"${x.id === current ? ' selected' : ''}>${esc(x.name)}</option>`);
    if (current && !list.some(x => x.id === current)) opts.unshift(`<option value="${esc(current)}" selected>${esc(current)} (unknown)</option>`);
    if (blank !== undefined) opts.unshift(`<option value=""${current ? '' : ' selected'}>${esc(blank)}</option>`);
    return `<select data-act="${act}" data-key="${act}">${opts.join('')}</select>`;
  }
  const extraText = extra => extra.map(([k, v]) => v === null ? k : `${k}: ${v}`).join(' · ');

  function renderTrainer(t) {
    const g = gymOf(t), i = data.trainers.indexOf(t);
    let html = `<div class="titleRow"><h2>${esc(trainerTitle(t) + rematch(t))}</h2><span class="sub">${esc(t.id)} · #${i}${t.location ? ' · ' + esc(t.location) : ''}</span></div>`;
    const bag = t.items.concat(Array(Math.max(0, meta.maxItems - t.items.length)).fill(''));

    html += `<div class="card"><div class="cardHead"><h3>Trainer</h3></div><div class="fields">
      <label>Name <input value="${esc(t.name)}" maxlength="${meta.maxName}" data-act="name" data-key="name" class="${t.name.length <= meta.maxName ? '' : 'bad'}"></label>
      <label>Class ${select('class', meta.classes, t.class, { blank: 'Pkmn Trainer (default)' })}</label>
      <label>Sprite ${select('pic', meta.pics, t.pic)}</label>
      <label>Gender ${select('gender', [{ id: 'Male', name: 'Male' }, { id: 'Female', name: 'Female' }], t.gender, { blank: '—' })}</label>
      <label>Music ${select('music', meta.music, t.music, { blank: 'Default' })}</label>
      <label><input type="checkbox" data-act="double"${t.double ? ' checked' : ''}> Double battle</label>
      <label>Gym <select data-act="gym" data-key="gym"><option value="">None</option>${data.gyms.map(x => `<option${x.name === t.gym ? ' selected' : ''}>${esc(x.name)}</option>`).join('')}</select></label>
    </div>
    ${t.extra.length ? `<p class="note">Also set in the file (kept as is): ${esc(extraText(t.extra))}</p>` : ''}
    <div class="subhead">Bag items the AI can use</div>
    <div class="fields">${bag.map((it, j) => `<input list="trainers-itemList" value="${esc(it ? label[it] || it : '')}" class="${!it || label[it] ? '' : 'bad'}" data-act="bagItem" data-j="${j}" data-key="bag|${j}" placeholder="None">`).join('')}</div>
    <div class="subhead">AI flags</div>
    <div class="fields ai">${meta.aiFlags.map(f => `<label title="${esc(f.help)}"><input type="checkbox" data-act="ai" data-flag="${f.id}"${t.ai.includes(f.id) ? ' checked' : ''}> ${esc(f.name)}</label>`).join('')}
      ${t.ai.filter(f => !label[f]).map(f => `<span class="warnTxt">Unknown flag ${esc(f)}</span>`).join('')}</div>
    </div>`;

    html += `<div class="card"><div class="cardHead"><h3>Party</h3>
      ${g && g.type ? `<span class="note">${esc(g.name)} rule: every Pokémon shares the ${typeBadge(g.type)} type</span>` : ''}</div>
      <table class="party"><tr><th></th><th>Pokémon</th><th>Type</th><th title="Blank means 100">Lv</th><th title="One number for all stats, or like 0 HP / 31 Atk / … . Blank means 31.">IVs</th><th>Held item</th><th title="Blank: the last moves it learns by level">Moves</th><th></th></tr>`;
    t.party.forEach((m, mi) => {
      const check = g ? typeCheck(m.species, g.type) : 'ok';
      const k = `${i}|${mi}`;
      const moves = m.moves.concat(Array(Math.max(0, meta.maxMoves - m.moves.length)).fill(''));
      const more = [m.nickname ? `Nickname ${m.nickname}` : '', m.gender ? `Gender ${m.gender}` : '', extraText(m.extra)].filter(Boolean).join(' · ');
      html += `<tr class="${check === 'bad' ? 'offType' : ''}">
        <td class="idx">${mi + 1}</td>
        <td><input list="speciesList" value="${esc(speciesLabel(m.species))}" class="${speciesById[m.species] ? '' : 'bad'}" data-act="species" data-i="${mi}" data-key="sp|${k}">${more ? `<div class="note" title="Kept as is">${esc(more)}</div>` : ''}</td>
        <td>${typesHtml(m.species)}${check === 'bad' ? `<div class="warnTxt">Not ${esc(g.type)} type</div>` : check === 'unknown' ? '<div class="note">type unknown</div>' : ''}</td>
        <td><input class="num" type="number" min="1" max="100" value="${m.level ?? ''}" placeholder="100" data-act="level" data-i="${mi}" data-key="lv|${k}"></td>
        <td><input class="ivs${validIvs(m.ivs) ? '' : ' bad'}" value="${esc(m.ivs)}" placeholder="31" data-act="ivs" data-i="${mi}" data-key="iv|${k}"></td>
        <td><input list="trainers-itemList" value="${esc(m.item ? label[m.item] || m.item : '')}" class="${!m.item || label[m.item] ? '' : 'bad'}" data-act="item" data-i="${mi}" data-key="it|${k}" placeholder="None"></td>
        <td class="moves">${moves.map((mv, j) => `<input list="trainers-moveList" value="${esc(mv ? label[mv] || mv : '')}" class="${!mv || label[mv] ? '' : 'bad'}" data-act="move" data-i="${mi}" data-j="${j}" data-key="mv|${k}|${j}" placeholder="${j === 0 && !m.moves.length ? 'Level-up moves' : '—'}">`).join('')}</td>
        <td class="rowBtns"><button class="link" data-act="up" data-i="${mi}" title="Move up"${mi ? '' : ' disabled'}>↑</button><button class="link" data-act="down" data-i="${mi}" title="Move down"${mi < t.party.length - 1 ? '' : ' disabled'}>↓</button><button class="link" data-act="removeMon" data-i="${mi}" title="Remove">✕</button></td></tr>`;
    });
    html += '</table>';
    if (t.party.length < meta.maxParty) html += '<button class="link" data-act="addMon">+ Add Pokémon</button>';
    html += '<p class="note">With no moves listed, a Pokémon knows the last moves it learns by level. Blank level means 100 and blank IVs mean 31 (trainerproc defaults).</p></div>';
    return html;
  }

  function validIvs(text) {
    const s = String(text || '').trim();
    if (!s || /^\d+$/.test(s)) return !s || +s <= 31;
    return s.split('/').every(p => { const m = p.trim().match(/^(\d+)\s+(HP|Atk|Def|SpA|SpD|Spe)$/); return m && +m[1] <= 31; });
  }

  function render() { App.keepFocus(() => { renderList(); renderMain(); }, root); }
  function changed() { dirty = true; App.markDirty(); setTimeout(render, 0); }

  // ---------- editing ----------
  const current = () => sel.kind === 'trainer' ? data.trainers[sel.i] : null;
  function newMon(t) {
    const last = t.party[t.party.length - 1];
    return { nickname: '', species: '', gender: '', item: '', level: last ? last.level : 10, ivs: last ? last.ivs : '', moves: [], extra: [], order: [] };
  }

  function onChange(e) {
    const el = e.target, act = el.dataset.act;
    if (!act) return;
    if (act === 'gymName' || act === 'gymType') {
      const g = data.gyms[sel.i];
      if (act === 'gymType') g.type = el.value;
      else {
        const name = el.value.trim();
        if (!name || data.gyms.some(x => x !== g && x.name === name)) { el.classList.add('bad'); return; }
        data.trainers.forEach(t => { if (t.gym === g.name) t.gym = name; });
        g.name = name;
      }
      return changed();
    }
    const t = current();
    if (!t) return;
    switch (act) {
      case 'name': t.name = el.value; break;
      case 'class': case 'pic': case 'music': case 'gender': case 'gym': t[act] = el.value; break;
      case 'double': t.double = el.checked; break;
      case 'bagItem': {
        const bag = t.items.concat(Array(Math.max(0, meta.maxItems - t.items.length)).fill(''));
        bag[+el.dataset.j] = lookup('item', el.value);
        t.items = bag.filter(Boolean);
        break;
      }
      case 'ai': {
        const f = el.dataset.flag;
        if (el.checked && !t.ai.includes(f)) t.ai.push(f);
        if (!el.checked) t.ai = t.ai.filter(x => x !== f);
        // Keep flags in the order battle_ai.h lists them, like the rest of the file.
        const order = meta.aiFlags.map(x => x.id);
        t.ai.sort((a, b) => (order.indexOf(a) + 1 || 999) - (order.indexOf(b) + 1 || 999));
        break;
      }
      default: {
        const m = t.party[+el.dataset.i];
        if (!m) return;
        if (act === 'species') m.species = parseSpecies(el.value);
        else if (act === 'level') m.level = el.value.trim() === '' ? null : Math.max(1, Math.min(100, parseInt(el.value, 10) || 1));
        else if (act === 'ivs') m.ivs = el.value.trim();
        else if (act === 'item') m.item = lookup('item', el.value);
        else if (act === 'move') {
          const moves = m.moves.concat(Array(Math.max(0, meta.maxMoves - m.moves.length)).fill(''));
          moves[+el.dataset.j] = lookup('move', el.value);
          m.moves = moves.filter(Boolean);
        } else return;
      }
    }
    changed();
  }

  function onClick(e) {
    const gb = e.target.closest('[data-groupby]');
    if (gb) { groupBy = gb.dataset.groupby; localStorage.setItem('trainers-groupBy', groupBy); renderList(); root.querySelector('.trn.sel')?.scrollIntoView({ block: 'center' }); return; }
    const row = e.target.closest('.trn');
    if (row) { sel = { kind: 'trainer', i: +row.dataset.i }; render(); return; }
    const grp = e.target.closest('.grp[data-gym]');
    if (grp) { sel = { kind: 'gym', i: +grp.dataset.gym }; render(); return; }
    const b = e.target.closest('button[data-act]');
    if (!b) return;
    const act = b.dataset.act;
    if (act === 'newGym') {
      let n = 1; while (data.gyms.some(g => g.name === `New gym ${n}`)) n++;
      data.gyms.push({ name: `New gym ${n}`, type: '' }); sel = { kind: 'gym', i: data.gyms.length - 1 };
      return changed();
    }
    if (act === 'deleteGym') { data.gyms.splice(+b.dataset.gym, 1); sel = { kind: 'trainer', i: -1 }; return changed(); }
    const t = current();
    if (!t) return;
    const i = +b.dataset.i;
    if (act === 'addMon') t.party.push(newMon(t));
    else if (act === 'removeMon') { if (t.party.length === 1) { alert('A trainer needs at least one Pokémon.'); return; } t.party.splice(i, 1); }
    else if (act === 'up' && i > 0) [t.party[i - 1], t.party[i]] = [t.party[i], t.party[i - 1]];
    else if (act === 'down' && i < t.party.length - 1) [t.party[i + 1], t.party[i]] = [t.party[i], t.party[i + 1]];
    else return;
    changed();
  }

  App.register({
    id: 'trainers',
    async init(el) {
      root = el;
      const [m, d] = await Promise.all([App.api('trainers', 'meta'), App.api('trainers', 'data')]);
      if (!m.ok || !d.ok) throw new Error(((m.body.errors || d.body.errors) || ['Could not load the trainer data']).join('; '));
      meta = m.body; data = d.body;
      buildLookups();
      ids = new Set(data.trainers.map(t => t.id));
      root.innerHTML = `<aside>
          <div class="search"><input id="trainers-search" placeholder="Search name, class, place, # or Pokémon…" autocomplete="off">
            <div class="segmented groupBy">Group by <button data-groupby="location">Location</button><button data-groupby="gym">Gym</button></div></div>
          <div id="trainers-list"></div>
          <div class="addGrp"><button data-act="newGym">+ New gym</button></div>
        </aside>
        <section id="trainers-main"></section>
        <datalist id="trainers-itemList">${meta.items.filter(i => label[i.id]).map(i => `<option value="${esc(label[i.id])}">`).join('')}</datalist>
        <datalist id="trainers-moveList">${meta.moves.filter(x => label[x.id]).map(x => `<option value="${esc(label[x.id])}">`).join('')}</datalist>`;
      const first = data.trainers.findIndex(t => t.gym);
      sel = { kind: 'trainer', i: first >= 0 ? first : 1 };
      root.addEventListener('change', onChange);
      root.addEventListener('click', onClick);
      $('search').addEventListener('input', e => { search = e.target.value.trim(); renderList(); });
    },
    show: render,
    isDirty: () => dirty,
    async save() {
      const res = await App.api('trainers', 'save', data);
      saveErrors = res.ok ? [] : (res.body.errors || ['Unknown error']);
      if (res.ok) dirty = false;
      render();
      return res.ok;
    },
  });
})();
