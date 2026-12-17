'use strict';
// Wild Pokémon editor tab: encounter tables plus a schematic region overview.
(() => {

const KIND_LABEL = { land: 'Grass / Cave', water: 'Surfing', rock_smash: 'Rock Smash', fishing: 'Fishing' };
const KIND_TAG = { land: 'Grass', water: 'Surf', rock_smash: 'Rock', fishing: 'Fish' };
const RATE_HELP = { land: 'Vanilla routes use 21, caves 7-10.', water: 'Vanilla surfing uses 1-5.', rock_smash: 'Vanilla uses 20-50.', fishing: 'Vanilla fishing uses 10-30.' };
const PALETTE = ['#4e79a7', '#f28e2b', '#59a14f', '#e15759', '#76b7b2', '#edc948', '#b07aa1', '#ff9da7', '#9c755f', '#bab0ac', '#2f6fde', '#8cd17d'];

let meta, all, data, root, D, version;  // D: the default time (tables without a time in their label)
const $ = id => root.querySelector('#wild-' + id);
let selected = 0, time = '', dirty = false, searchText = '';
let saveErrors = [];  // shown at the top of the tables view until the next successful save
const { esc, titleCase, speciesLabel, typesHtml, parseSpecies, speciesById } = App;
const percentRows = {};  // per group: rows the user typed in "by species" mode

// ---------- names ----------
function timeLabel(t) { return t === D ? 'Default' : meta.timeLabels[t]; }
function mapLabel(i) {
  const id = data.maps[i].map;
  let name = App.mapName(id);
  const same = data.maps.map((m, j) => [m.map, j]).filter(([m]) => m === id);
  if (same.length > 1) name += ' (set ' + same.findIndex(([, j]) => j === i) + ')';
  return name;
}

// ---------- slot helpers ----------
function groupsFor(kind) {
  const rates = meta.slotRates[kind];
  if (kind === 'fishing') return meta.fishingRods.map(([name, a, b]) => ({ name, start: a, end: b, rates: rates.slice(a, b) }));
  return [{ name: '', start: 0, end: rates.length, rates }];
}
function groupKey(kind, g) { return [version, selected, time, kind, g.start].join('|'); }
function rowsFromSlots(slots, g) {
  const rows = [], byId = {};
  for (let i = g.start; i < g.end; i++) {
    const s = slots[i], pct = g.rates[i - g.start];
    if (!byId[s.species]) { byId[s.species] = { species: s.species, target: 0, min: s.min, max: s.max }; rows.push(byId[s.species]); }
    const r = byId[s.species];
    r.target += pct; r.min = Math.min(r.min, s.min); r.max = Math.max(r.max, s.max);
  }
  return rows;
}
function achieved(slots, g) {
  const out = {};
  for (let i = g.start; i < g.end; i++) out[slots[i].species] = (out[slots[i].species] || 0) + g.rates[i - g.start];
  return out;
}

// Assign each slot to a species so the per-species chances land as close as possible to the targets.
function fitSlots(rates, targets) {
  const total = targets.reduce((a, b) => a + b, 0) || 1;
  const goal = targets.map(t => t * 100 / total);
  const n = rates.length, m = goal.length;
  const order = rates.map((r, i) => i).sort((a, b) => rates[b] - rates[a] || a - b);
  const assign = new Array(n), got = new Array(m).fill(0);
  for (const i of order) {
    let best = 0, bestGap = -Infinity;
    for (let j = 0; j < m; j++) { const gap = goal[j] - got[j]; if (gap > bestGap) { bestGap = gap; best = j; } }
    assign[i] = best; got[best] += rates[i];
  }
  const cost = g => g.reduce((s, v, j) => s + Math.abs(v - goal[j]) + (goal[j] > 0 && v === 0 ? 1000 : 0), 0);
  let current = cost(got), improved = true, guard = 0;
  while (improved && guard++ < 500) {
    improved = false;
    for (let i = 0; i < n; i++) for (let j = 0; j < m; j++) {      // move one slot
      if (assign[i] === j) continue;
      const g2 = got.slice(); g2[assign[i]] -= rates[i]; g2[j] += rates[i];
      const c = cost(g2);
      if (c < current - 1e-9) { got.splice(0, m, ...g2); assign[i] = j; current = c; improved = true; }
    }
    for (let a = 0; a < n; a++) for (let b = a + 1; b < n; b++) {  // swap two slots
      if (assign[a] === assign[b] || rates[a] === rates[b]) continue;
      const g2 = got.slice(); const d = rates[a] - rates[b];
      g2[assign[a]] -= d; g2[assign[b]] += d;
      const c = cost(g2);
      if (c < current - 1e-9) { got.splice(0, m, ...g2); [assign[a], assign[b]] = [assign[b], assign[a]]; current = c; improved = true; }
    }
  }
  return assign;
}

function applyRows(kind, g) {
  const info = data.maps[selected][time][kind];
  const rows = percentRows[groupKey(kind, g)].filter(r => r.species && r.target > 0);
  if (!rows.length) return;
  const assign = fitSlots(g.rates, rows.map(r => r.target));
  assign.forEach((j, k) => {
    const r = rows[j], old = info.slots[g.start + k];
    // Keep a slot's own levels when its species didn't change and the row's levels weren't edited.
    if (old.species === r.species && !r.levelsEdited) return;
    info.slots[g.start + k] = { species: r.species, min: r.min, max: r.max };
  });
  markDirty();
}

// ---------- rendering ----------

function entrySpecies(entry) {
  const set = new Set();
  for (const t of meta.times) for (const k in (entry[t] || {})) for (const s of entry[t][k].slots) set.add(s.species);
  return set;
}

function renderList() {
  const q = searchText.trim().toLowerCase();
  const list = $('mapList');
  const order = data.maps.map((m, i) => i).sort((a, b) => mapLabel(a).localeCompare(mapLabel(b), undefined, { numeric: true }));
  const items = order.map(i => { const entry = data.maps[i];
    const name = mapLabel(i);
    let match = '';
    if (q) {
      if (!name.toLowerCase().includes(q)) {
        const hits = [...entrySpecies(entry)].map(speciesLabel).filter(n => n.toLowerCase().includes(q));
        if (!hits.length) return '';
        match = hits.join(', ');
      }
    }
    const kinds = meta.encounterTypes.filter(k => entry[D] && entry[D][k]).map(k => KIND_TAG[k]);
    const timed = meta.times.some(t => t !== D && entry[t] && Object.keys(entry[t]).length);
    return `<div class="mapItem${i === selected ? ' sel' : ''}" data-i="${i}"><span class="name">${esc(name)}${match ? `<span class="match">${esc(match)}</span>` : ''}</span><span class="tags">${kinds.join(' · ')}${timed ? ' · ☾' : ''}${entry.shared ? ' · FR+LG' : ''}</span></div>`;
  }).join('');
  list.innerHTML = items || '<div class="mapItem" style="color:var(--muted)">No matches</div>';
}

function renderAddSelect() {
  const used = new Set(data.maps.map(m => m.map));
  const opts = App.common.maps.filter(m => !used.has(m.id)).map(m => [m.id, App.mapName(m.id)]).sort((a, b) => a[1].localeCompare(b[1]));
  $('addMapSelect').innerHTML = '<option value="">Map with no encounters yet…</option>' + opts.map(([id, n]) => `<option value="${id}">${esc(n)}</option>`).join('');
}


function renderContent() {
  const el = $('content');
  const entry = data.maps[selected];
  if (!entry) { el.innerHTML = '<p>No maps.</p>'; return; }
  let html = saveErrors.length ? App.errorsHtml(saveErrors) : '';
  html += `<div class="titleRow"><h2>${esc(mapLabel(selected))}</h2><span class="sub">${esc(entry.map)}</span><span class="spacer" style="flex:1"></span><button class="danger" data-act="removeMap">Remove all encounters here</button></div>`;
  if (entry.shared) html += `<p class="note">One table for both FireRed and LeafGreen (${esc(entry.label)}_Frlg, as Porymap makes it). Change it in only one game and it is saved as two separate tables.</p>`;
  if (entry.map === 'MAP_SIX_ISLAND_ALTERING_CAVE') html += '<p class="note">Altering Cave picks one of its sets from VAR_ALTERING_CAVE_WILD_SET.</p>';
  html += '<div class="tabs">' + meta.times.map(t => {
    const has = t !== D && entry[t] && Object.keys(entry[t]).length;
    return `<div class="tab${t === time ? ' sel' : ''}" data-time="${t}">${timeLabel(t)}${has ? ' <span class="dot">●</span>' : ''}</div>`;
  }).join('') + '</div>';
  const off = meta.timeEncounters ? '' : 'Time-of-day tables are off (OW_TIME_OF_DAY_ENCOUNTERS in include/config/overworld.h)';
  if (time === D) html += `<p class="note" style="margin:-6px 0 12px">${off ? 'Used at all times. ' + off + '.' : `Used in the ${meta.timeLabels[D].toLowerCase()} and at any time with no table of its own.`}</p>`;
  else html += `<p class="note" style="margin:-6px 0 12px">${off ? off + ', so the game ignores these for now. ' : ''}During the ${time}, each encounter type uses the Default table unless you make a ${time} version of it here.</p>`;
  for (const kind of meta.encounterTypes) html += renderCard(entry, kind);
  el.innerHTML = html;
}

function renderCard(entry, kind) {
  const own = entry[time] && entry[time][kind];
  const fallback = time !== D && !own && entry[D] && entry[D][kind];
  let html = `<div class="card"><div class="cardHead"><h3>${KIND_LABEL[kind]}</h3>`;
  const twin = twinInfo(entry, time, kind);
  const copyBtn = twin && JSON.stringify(twin.info) !== JSON.stringify(own || null)
    ? `<button data-act="copyTwin" data-kind="${kind}" title="Replace this table with ${twin.other}'s">Copy from ${twin.other}</button>` : '';
  if (!own) {
    html += '</div><div class="empty">' + copyBtn;
    if (fallback) html += `<span>Uses the Default table (${summaryText(entry[D][kind], kind)}).</span><button data-act="override" data-kind="${kind}">Make a ${time} version</button>`;
    else html += `<span>No ${KIND_LABEL[kind].toLowerCase()} encounters${time !== D ? ' at any time' : ''}.</span><button data-act="add" data-kind="${kind}">Add ${KIND_LABEL[kind].toLowerCase()} encounters</button>`;
    return html + '</div></div>';
  }
  html += `<label>Encounter rate <input class="num" type="number" min="0" max="255" value="${own.rate}" data-act="rate" data-kind="${kind}" data-key="rate|${kind}"></label><span class="rateHelp">${RATE_HELP[kind]}</span><span class="spacer"></span>`;
  html += copyBtn + `<button class="danger" data-act="removeKind" data-kind="${kind}">${time === D ? 'Remove' : 'Back to Default table'}</button></div>`;
  for (const g of groupsFor(kind)) html += renderGroup(own, kind, g);
  return html + '</div>';
}

function summaryText(info, kind) {
  const a = achieved(info.slots, { start: 0, end: info.slots.length, rates: meta.slotRates[kind] });
  return Object.keys(a).map(speciesLabel).slice(0, 4).join(', ') + (Object.keys(a).length > 4 ? '…' : '');
}

function renderGroup(info, kind, g) {
  const key = groupKey(kind, g);
  if (!percentRows[key]) percentRows[key] = rowsFromSlots(info.slots, g);
  const rows = percentRows[key];
  const got = achieved(info.slots, g);
  const colorOf = {}; Object.keys(got).forEach((id, i) => colorOf[id] = PALETTE[i % PALETTE.length]);

  let html = `<div class="group">${g.name ? `<h4>${g.name}</h4>` : ''}<div class="bar">`;
  for (const [id, pct] of Object.entries(got)) html += `<div style="flex:${pct};background:${colorOf[id]}" title="${esc(speciesLabel(id))} ${pct}%">${pct >= 8 ? esc(speciesLabel(id)) + ' ' + pct + '%' : ''}</div>`;
  html += '</div>';

  const totalTarget = rows.reduce((s, r) => s + (r.species ? +r.target || 0 : 0), 0);
  html += '<table><tr><th></th><th>Pokémon</th><th>Type</th><th>Want %</th><th>Gets %</th><th>Min Lv</th><th>Max Lv</th><th></th></tr>';
  rows.forEach((r, ri) => {
    const pct = got[r.species] || 0;
    const want = totalTarget ? r.target * 100 / totalTarget : 0;
    const off = r.species && Math.abs(pct - want) >= 1;
    const k = `${kind}|${g.start}|${ri}`;
    html += `<tr><td><span class="swatch" style="background:${colorOf[r.species] || 'transparent'}"></span></td>
      <td><input list="speciesList" value="${esc(speciesLabel(r.species))}" class="${r.species && speciesById[r.species] ? '' : 'bad'}" data-act="rowSpecies" data-kind="${kind}" data-g="${g.start}" data-r="${ri}" data-key="sp|${k}" placeholder="Pokémon"></td>
      <td>${typesHtml(r.species)}</td>
      <td><input class="num" type="number" min="0" max="100" value="${r.target}" data-act="rowField" data-f="target" data-kind="${kind}" data-g="${g.start}" data-r="${ri}" data-key="t|${k}"></td>
      <td class="pct${off ? ' off' : ''}" title="${off ? 'The fixed slot odds can\'t hit ' + want.toFixed(1) + '% exactly' : ''}">${pct}%</td>
      <td><input class="num" type="number" min="1" max="100" value="${r.min}" data-act="rowField" data-f="min" data-kind="${kind}" data-g="${g.start}" data-r="${ri}" data-key="mn|${k}"></td>
      <td><input class="num" type="number" min="1" max="100" value="${r.max}" data-act="rowField" data-f="max" data-kind="${kind}" data-g="${g.start}" data-r="${ri}" data-key="mx|${k}"></td>
      <td><button class="link" data-act="rowRemove" data-kind="${kind}" data-g="${g.start}" data-r="${ri}" title="Remove">✕</button></td></tr>`;
  });
  html += `</table><button class="link" data-act="rowAdd" data-kind="${kind}" data-g="${g.start}">+ Add Pokémon</button>`;
  if (totalTarget && Math.abs(totalTarget - 100) > 0.01) html += `<div class="warn">"Want %" adds up to ${totalTarget}; it's scaled to 100%.</div>`;
  const named = rows.filter(r => r.species && r.target > 0);
  const missing = named.filter(r => !got[r.species]);
  if (missing.length) html += `<div class="warn">Not enough slots for ${missing.map(r => esc(speciesLabel(r.species))).join(', ')}. This table has ${g.end - g.start} slots.</div>`;

  html += `<details><summary>Individual slots (fixed odds: ${g.rates.join(' / ')})</summary><table><tr><th>Slot</th><th>Odds</th><th>Pokémon</th><th>Min Lv</th><th>Max Lv</th></tr>`;
  for (let i = g.start; i < g.end; i++) {
    const s = info.slots[i];
    html += `<tr><td>${i + 1}</td><td>${g.rates[i - g.start]}%</td>
      <td><input list="speciesList" value="${esc(speciesLabel(s.species))}" class="${speciesById[s.species] ? '' : 'bad'}" data-act="slotSpecies" data-kind="${kind}" data-s="${i}" data-key="ss|${kind}|${i}"> ${typesHtml(s.species)}</td>
      <td><input class="num" type="number" min="1" max="100" value="${s.min}" data-act="slotField" data-f="min" data-kind="${kind}" data-s="${i}" data-key="smn|${kind}|${i}"></td>
      <td><input class="num" type="number" min="1" max="100" value="${s.max}" data-act="slotField" data-f="max" data-kind="${kind}" data-s="${i}" data-key="smx|${kind}|${i}"></td></tr>`;
  }
  return html + '</table></details></div>';
}

function render() { App.keepFocus(() => { renderList(); renderContent(); }, root); }

// ---------- editing ----------
function markDirty() { dirty = true; App.markDirty(); }
function clearRows() { for (const k in percentRows) delete percentRows[k]; }
function groupByStart(kind, start) { return groupsFor(kind).find(g => g.start === +start); }
function emptyInfo(kind) {
  const n = meta.slotRates[kind].length;
  return { rate: { land: 21, water: 1, rock_smash: 20, fishing: 20 }[kind], slots: Array.from({ length: n }, () => ({ species: '', min: 5, max: 5 })) };
}

function clampLevel(v) { v = parseInt(v, 10); return isNaN(v) ? 1 : Math.max(1, Math.min(100, v)); }

function onChange(e) {
  const t = e.target, act = t.dataset.act;
  if (!act) return;
  const entry = data.maps[selected], kind = t.dataset.kind;
  const info = entry[time] && entry[time][kind];
  if (act === 'rate') { info.rate = Math.max(0, Math.min(255, parseInt(t.value, 10) || 0)); markDirty(); }
  else if (act === 'rowSpecies' || act === 'rowField') {
    const g = groupByStart(kind, t.dataset.g), row = percentRows[groupKey(kind, g)][+t.dataset.r];
    if (act === 'rowSpecies') row.species = parseSpecies(t.value);
    else if (t.dataset.f === 'target') row.target = Math.max(0, parseFloat(t.value) || 0);
    else { row[t.dataset.f] = clampLevel(t.value); row.levelsEdited = true; if (row.min > row.max) { if (t.dataset.f === 'min') row.max = row.min; else row.min = row.max; } }
    applyRows(kind, g);
  } else if (act === 'slotSpecies' || act === 'slotField') {
    const s = info.slots[+t.dataset.s];
    if (act === 'slotSpecies') s.species = parseSpecies(t.value);
    else { s[t.dataset.f] = clampLevel(t.value); if (s.min > s.max) { if (t.dataset.f === 'min') s.max = s.min; else s.min = s.max; } }
    delete percentRows[groupKey(kind, groupsFor(kind).find(g => +t.dataset.s >= g.start && +t.dataset.s < g.end))];
    markDirty();
  }
  setTimeout(render, 0);
}

function onClick(e) {
  const item = e.target.closest('.mapItem[data-i]');
  if (item) { selected = +item.dataset.i; time = D; clearRows(); render(); return; }
  const tab = e.target.closest('.tab');
  if (tab) { time = tab.dataset.time; clearRows(); render(); return; }
  const b = e.target.closest('button[data-act]');
  if (!b) return;
  const entry = data.maps[selected], kind = b.dataset.kind, act = b.dataset.act;
  if (act === 'add' || act === 'override') {
    entry[time] = entry[time] || {};
    entry[time][kind] = act === 'override' ? JSON.parse(JSON.stringify(entry[D][kind])) : emptyInfo(kind);
    if (act === 'add') for (const g of groupsFor(kind)) percentRows[groupKey(kind, g)] = [{ species: '', target: 100, min: 5, max: 5 }];
    markDirty();
  } else if (act === 'copyTwin') {
    const twin = twinInfo(entry, time, kind);
    if (!twin) return;
    entry[time] = entry[time] || {};
    entry[time][kind] = JSON.parse(JSON.stringify(twin.info));
    clearRows(); markDirty();
  } else if (act === 'removeKind') {
    if (time === D && !confirm(`Remove all ${KIND_LABEL[kind].toLowerCase()} encounters on this map?`)) return;
    delete entry[time][kind];
    if (time !== D && !Object.keys(entry[time]).length) delete entry[time];
    clearRows(); markDirty();
  } else if (act === 'removeMap') {
    if (!confirm(`Remove ${mapLabel(selected)} from the encounter list? It will have no wild Pokémon.`)) return;
    data.maps.splice(selected, 1); selected = Math.max(0, selected - 1); time = D; clearRows(); renderAddSelect(); markDirty();
  } else if (act === 'rowAdd') {
    const g = groupByStart(kind, b.dataset.g);
    percentRows[groupKey(kind, g)].push({ species: '', target: 10, min: 5, max: 5 });
  } else if (act === 'rowRemove') {
    const g = groupByStart(kind, b.dataset.g), rows = percentRows[groupKey(kind, g)];
    if (rows.filter(r => r.species && r.target > 0).length <= 1 && rows[+b.dataset.r].species) { alert('A table needs at least one Pokémon. Use Remove to delete the whole table.'); return; }
    rows.splice(+b.dataset.r, 1); applyRows(kind, g);
  }
  render();
}

function addMap() {
  const id = $('addMapSelect').value;
  if (!id) return;
  data.maps.push({ map: id, label: newLabel(id), [D]: {} });
  selected = data.maps.length - 1; time = D; clearRows(); searchText = ''; $('search').value = '';
  renderAddSelect(); markDirty(); render();
  root.querySelector('.mapItem.sel')?.scrollIntoView({ block: 'nearest' });
}

// Label for a new map's tables, in the style of the others: MAP_ROUTE1 (folder Route1_Frlg) -> sRoute1.
function newLabel(id) {
  const base = 's' + (meta.mapLabels[id] || id.replace(/^MAP_/, '')).replace(/_Frlg$/, '').replace(/[^A-Za-z0-9]/g, '');
  const used = new Set(meta.versions.flatMap(v => all[v].maps.map(m => m.label)));
  let label = base, n = 2;
  while (used.has(label)) label = `${base}_${n++}`;
  return label;
}

function cleaned() {
  // Drop empty containers so the saved file stays tidy.
  const out = JSON.parse(JSON.stringify(all));
  for (const v of meta.versions) for (const m of out[v].maps) for (const t of meta.times) if (m[t] && !Object.keys(m[t]).length) delete m[t];
  return out;
}

// The same map's table in the other game, or null.
function twinInfo(entry, t, kind) {
  const other = meta.versions.find(v => v !== version);
  const twin = other && all[other].maps.find(m => m.map === entry.map && m.label === entry.label)
    || other && all[other].maps.find(m => m.map === entry.map);
  return twin && twin[t] && twin[t][kind] ? { other, info: twin[t][kind] } : null;
}

function setVersion(v) {
  // Stay on the same map (and time tab) when switching games, if the other game has it.
  const cur = data && data.maps[selected];
  version = v; data = all[v]; clearRows(); ovPinned = null;
  const same = cur ? data.maps.findIndex(m => m.map === cur.map && m.label === cur.label) : -1;
  const sameMap = cur ? data.maps.findIndex(m => m.map === cur.map) : -1;
  selected = same >= 0 ? same : sameMap >= 0 ? sameMap : 0;
  if (selected !== same && selected !== sameMap) time = D;
  renderAddSelect();
  if (root.classList.contains('overviewMode')) renderOverview(); else render();
}

async function save() {
  const res = await App.api('wild', 'save', cleaned());
  saveErrors = res.ok ? [] : (res.body.errors || ['Unknown error']);
  if (res.ok) dirty = false;
  if (!res.ok && root.classList.contains('overviewMode')) setMode('edit');
  else if (!root.classList.contains('overviewMode')) render();
  return res.ok;
}


// ================= Overview (schematic region map) =================
// Each location: [label, kind, x, y, w, h, map rules]. A rule ending in '*' matches that prefix
// (e.g. every floor of a cave); any other rule must match the map constant exactly.
const KANTO = [
  ['Indigo Plateau', 'city', 0, 0.3, 2.2, 1.3, ['MAP_INDIGO_PLATEAU_EXTERIOR']],
  ['Victory Road', 'dungeon', 0, 2, 2.2, 1.6, ['MAP_VICTORY_ROAD*']],
  ['23', 'route', 0.6, 4, 1, 6.2, ['MAP_ROUTE23']],
  ['22', 'route', 0.6, 10.5, 3.4, 1, ['MAP_ROUTE22']],
  ['Viridian City', 'city', 4, 10, 2, 2, ['MAP_VIRIDIAN_CITY']],
  ['1', 'route', 4.5, 12.3, 1, 3.4, ['MAP_ROUTE1']],
  ['Pallet Town', 'city', 4, 16, 2, 2, ['MAP_PALLET_TOWN']],
  ['21', 'route', 4.5, 18.3, 1, 3.4, ['MAP_ROUTE21_NORTH', 'MAP_ROUTE21_SOUTH']],
  ['Cinnabar Island', 'city', 3, 22, 2.6, 2, ['MAP_CINNABAR_ISLAND']],
  ['Pokémon Mansion', 'dungeon', 0, 22, 2.7, 2, ['MAP_POKEMON_MANSION*']],
  ['2', 'route', 4.5, 5.3, 1, 4.4, ['MAP_ROUTE2']],
  ['Viridian Forest', 'dungeon', 2.3, 6, 2, 2.6, ['MAP_VIRIDIAN_FOREST']],
  ['Pewter City', 'city', 4, 3, 2, 2, ['MAP_PEWTER_CITY']],
  ['3', 'route', 6.3, 3.5, 3.4, 1, ['MAP_ROUTE3']],
  ['Mt. Moon', 'dungeon', 10, 3, 1.9, 2, ['MAP_MT_MOON*']],
  ['4', 'route', 12.2, 3.5, 2, 1, ['MAP_ROUTE4']],
  ['Cerulean City', 'city', 14.5, 3, 2, 2, ['MAP_CERULEAN_CITY']],
  ['Cerulean Cave', 'dungeon', 12, 1, 2.2, 1.7, ['MAP_CERULEAN_CAVE*']],
  ['24', 'route', 15, 0.3, 1, 2.4, ['MAP_ROUTE24']],
  ['25', 'route', 16.3, 0.3, 4, 1, ['MAP_ROUTE25']],
  ['9', 'route', 16.8, 3.5, 3.4, 1, ['MAP_ROUTE9']],
  ['10', 'route', 20.5, 3.5, 1, 5.7, ['MAP_ROUTE10']],
  ['Rock Tunnel', 'dungeon', 18.4, 5.2, 1.9, 1.8, ['MAP_ROCK_TUNNEL*']],
  ['Power Plant', 'dungeon', 21.8, 4.8, 2, 1.6, ['MAP_POWER_PLANT']],
  ['Lavender Town', 'city', 20, 9.5, 2, 2, ['MAP_LAVENDER_TOWN']],
  ['Pokémon Tower', 'dungeon', 22.3, 9.5, 1.9, 2, ['MAP_POKEMON_TOWER*']],
  ['5', 'route', 15, 5.3, 1, 2.4, ['MAP_ROUTE5']],
  ['Saffron City', 'city', 14.5, 8, 2, 2.4, ['MAP_SAFFRON_CITY']],
  ['6', 'route', 15, 10.7, 1, 2, ['MAP_ROUTE6']],
  ['Vermilion City', 'city', 14.5, 13, 2, 2, ['MAP_VERMILION_CITY']],
  ['S.S. Anne', 'dungeon', 14.5, 15.3, 2, 1, ['MAP_SSANNE*']],
  ["Diglett's Cave", 'dungeon', 16.8, 11.6, 2.2, 1.5, ['MAP_DIGLETTS_CAVE*']],
  ['11', 'route', 16.8, 13.5, 3.4, 1, ['MAP_ROUTE11']],
  ['7', 'route', 11.8, 8.7, 2.4, 1, ['MAP_ROUTE7']],
  ['Celadon City', 'city', 8.6, 8.2, 2.9, 2, ['MAP_CELADON_CITY']],
  ['8', 'route', 16.8, 9.8, 2.9, 1, ['MAP_ROUTE8']],
  ['12', 'route', 20.5, 11.8, 1, 4.6, ['MAP_ROUTE12']],
  ['13', 'route', 18.2, 16.6, 3.3, 1, ['MAP_ROUTE13']],
  ['14', 'route', 17, 16.6, 1, 3.3, ['MAP_ROUTE14']],
  ['15', 'route', 13.3, 19, 3.4, 1, ['MAP_ROUTE15']],
  ['Fuchsia City', 'city', 10.5, 18.5, 2.5, 2, ['MAP_FUCHSIA_CITY']],
  ['Safari Zone', 'dungeon', 10.5, 15.8, 2.5, 2.4, ['MAP_SAFARI_ZONE*']],
  ['16', 'route', 6, 8.7, 2.3, 1, ['MAP_ROUTE16']],
  ['17', 'route', 6, 10, 1, 8.4, ['MAP_ROUTE17']],
  ['18', 'route', 6, 18.7, 4.2, 1, ['MAP_ROUTE18']],
  ['19', 'route', 11.2, 20.8, 1, 1.9, ['MAP_ROUTE19']],
  ['20', 'route', 5.9, 22.5, 5.3, 1, ['MAP_ROUTE20']],
  ['Seafoam Islands', 'dungeon', 7.6, 21.6, 2, 1.6, ['MAP_SEAFOAM_ISLANDS*']],
];
const SEVII = [
  ['Mt. Ember', 'dungeon', 0, 0, 2.6, 1.5, ['MAP_MT_EMBER*']],
  ['Kindle Road', 'route', 0.8, 1.8, 1, 3, ['MAP_ONE_ISLAND_KINDLE_ROAD']],
  ['One Island', 'city', 0, 5.1, 2.6, 1.4, ['MAP_ONE_ISLAND']],
  ['Treasure Beach', 'route', 0, 6.8, 2.6, 1.2, ['MAP_ONE_ISLAND_TREASURE_BEACH']],
  ['Cape Brink', 'route', 3.3, 3.4, 2.2, 1.4, ['MAP_TWO_ISLAND_CAPE_BRINK']],
  ['Two Island', 'city', 3.3, 5.1, 2.2, 1.4, ['MAP_TWO_ISLAND']],
  ['Berry Forest', 'dungeon', 6.2, 1.6, 2.4, 1.5, ['MAP_THREE_ISLAND_BERRY_FOREST']],
  ['Bond Bridge', 'route', 6.2, 3.4, 2.4, 1.4, ['MAP_THREE_ISLAND_BOND_BRIDGE']],
  ['Three Island', 'city', 6.2, 5.1, 2.4, 1.4, ['MAP_THREE_ISLAND']],
  ['Three Isl. Port', 'route', 6.2, 6.8, 2.4, 1.2, ['MAP_THREE_ISLAND_PORT']],
  ['Four Island', 'city', 10.5, 0, 2.4, 1.4, ['MAP_FOUR_ISLAND']],
  ['Icefall Cave', 'dungeon', 13.2, 0, 2.4, 1.4, ['MAP_FOUR_ISLAND_ICEFALL_CAVE*']],
  ['Five Island', 'city', 10.5, 2.2, 2.4, 1.4, ['MAP_FIVE_ISLAND']],
  ['Five Isl. Meadow', 'route', 13.2, 2.2, 2.4, 1.4, ['MAP_FIVE_ISLAND_MEADOW']],
  ['Memorial Pillar', 'route', 15.9, 2.2, 2.4, 1.4, ['MAP_FIVE_ISLAND_MEMORIAL_PILLAR']],
  ['Water Labyrinth', 'route', 10.5, 3.9, 2.4, 1.3, ['MAP_FIVE_ISLAND_WATER_LABYRINTH']],
  ['Resort Gorgeous', 'route', 13.2, 3.9, 2.4, 1.3, ['MAP_FIVE_ISLAND_RESORT_GORGEOUS']],
  ['Lost Cave', 'dungeon', 15.9, 3.9, 2.4, 1.3, ['MAP_FIVE_ISLAND_LOST_CAVE*']],
  ['Outcast Island', 'route', 9.6, 6, 2.2, 1.4, ['MAP_SIX_ISLAND_OUTCAST_ISLAND']],
  ['Green Path', 'route', 12.1, 6, 2.2, 1.4, ['MAP_SIX_ISLAND_GREEN_PATH']],
  ['Six Island', 'city', 14.6, 6, 2.2, 1.4, ['MAP_SIX_ISLAND']],
  ['Water Path', 'route', 17.1, 6, 2.2, 1.4, ['MAP_SIX_ISLAND_WATER_PATH']],
  ['Pattern Bush', 'dungeon', 12.1, 7.7, 2.2, 1.4, ['MAP_SIX_ISLAND_PATTERN_BUSH']],
  ['Altering Cave', 'dungeon', 14.6, 7.7, 2.2, 1.4, ['MAP_SIX_ISLAND_ALTERING_CAVE']],
  ['Ruin Valley', 'route', 17.1, 7.7, 2.2, 1.4, ['MAP_SIX_ISLAND_RUIN_VALLEY']],
  ['Trainer Tower', 'route', 20, 4.3, 2.4, 1.4, ['MAP_SEVEN_ISLAND_TRAINER_TOWER']],
  ['Seven Island', 'city', 20, 6, 2.4, 1.4, ['MAP_SEVEN_ISLAND']],
  ['Sevault Canyon', 'route', 20, 7.7, 2.4, 1.4, ['MAP_SEVEN_ISLAND_SEVAULT_CANYON*']],
  ['Tanoby Ruins', 'dungeon', 20, 9.4, 2.4, 1.4, ['MAP_SEVEN_ISLAND_TANOBY_RUINS*']],
];
const OV_SCALE = 34;
let ovSpecies = '', ovType = '', ovTime = '', ovPinned = null;
const ovKinds = new Set(['land', 'water', 'rock_smash', 'fishing']);

function ruleMatches(rule, id) { return rule.endsWith('*') ? id.startsWith(rule.slice(0, -1)) : id === rule; }
function locationIndices(loc) {
  return data.maps.map((m, i) => i).filter(i => loc[6].some(r => ruleMatches(r, data.maps[i].map)));
}
function unplacedIndices() {
  const all = KANTO.concat(SEVII);
  return data.maps.map((m, i) => i).filter(i => !all.some(loc => loc[6].some(r => ruleMatches(r, data.maps[i].map))));
}
function effectiveInfo(entry, kind) { return (entry[ovTime] && entry[ovTime][kind]) || (entry[D] && entry[D][kind]); }

// [{method, list: [{species, pct, min, max}]}] for one map entry, honoring the time and method filters.
function encounterLines(entry) {
  const out = [];
  for (const kind of meta.encounterTypes) {
    if (!ovKinds.has(kind)) continue;
    const info = effectiveInfo(entry, kind);
    if (!info) continue;
    for (const g of groupsFor(kind)) {
      const byId = {}, list = [];
      for (let i = g.start; i < g.end; i++) {
        const s = info.slots[i];
        if (!byId[s.species]) { byId[s.species] = { species: s.species, pct: 0, min: s.min, max: s.max }; list.push(byId[s.species]); }
        const r = byId[s.species]; r.pct += g.rates[i - g.start]; r.min = Math.min(r.min, s.min); r.max = Math.max(r.max, s.max);
      }
      list.sort((a, b) => b.pct - a.pct);
      out.push({ method: g.name || KIND_LABEL[kind], list });
    }
  }
  return out;
}
function speciesMatches(id) {
  if (ovSpecies && id !== ovSpecies) return false;
  if (ovType && !((speciesById[id] || {}).types || []).includes(ovType)) return false;
  return true;
}
// Best chance (in %) of meeting a matching Pokémon with one method at this location, or 0.
function locationScore(indices) {
  let best = 0;
  for (const i of indices) for (const line of encounterLines(data.maps[i])) {
    const sum = line.list.filter(r => speciesMatches(r.species)).reduce((s, r) => s + r.pct, 0);
    best = Math.max(best, sum);
  }
  return best;
}

function renderRegion(title, locs, svgId) {
  const filtering = ovSpecies || ovType;
  let maxX = 0, maxY = 0;
  for (const l of locs) { maxX = Math.max(maxX, l[2] + l[4]); maxY = Math.max(maxY, l[3] + l[5]); }
  const W = maxX * OV_SCALE + 8, H = maxY * OV_SCALE + 8;
  let svg = `<h3 class="ovTitle">${title}</h3><svg id="${svgId}" width="${W}" height="${H}" viewBox="-4 -4 ${W} ${H}">`;
  locs.forEach((l, li) => {
    const [label, kind, x, y, w, h] = l;
    const idx = locationIndices(l);
    const has = idx.some(i => encounterLines(data.maps[i]).length);
    let cls = `loc ${kind}${has ? '' : ' none'}`, style = '';
    if (filtering) {
      const score = locationScore(idx);
      if (score > 0) { cls += ' hit'; style = `fill-opacity:${(0.35 + 0.65 * Math.min(1, score / 60)).toFixed(2)}`; }
      else cls += ' dim';
    }
    if (ovPinned && ovPinned[0] === svgId && ovPinned[1] === li) cls += ' pinned';
    const px = x * OV_SCALE, py = y * OV_SCALE, pw = w * OV_SCALE, ph = h * OV_SCALE;
    const text = kind === 'route' && /^\d+$/.test(label) ? label : label;
    const vertical = kind === 'route' && h > w * 2 && !/^\d+$/.test(label);
    svg += `<g class="${cls}" data-region="${svgId}" data-loc="${li}"><rect x="${px}" y="${py}" width="${pw}" height="${ph}" rx="4" style="${style}"></rect>`;
    const lines = wrapLabel(text, vertical ? ph : pw, vertical ? pw : ph);
    const cx = px + pw / 2, cy = py + ph / 2;
    svg += `<text x="${cx}" y="${cy}" ${vertical ? `transform="rotate(-90 ${cx} ${cy})"` : ''}>` +
      lines.map((t, k) => `<tspan x="${cx}" dy="${k === 0 ? -(lines.length - 1) * 6 : 12}">${esc(t)}</tspan>`).join('') + '</text></g>';
  });
  return svg + '</svg>';
}
// Breaks a label into lines that fit the box (about 6px per character, 12px per line).
function wrapLabel(text, widthPx, heightPx) {
  const maxChars = Math.max(2, Math.floor((widthPx - 4) / 6));
  const maxLines = Math.max(1, Math.floor(heightPx / 12));
  const lines = [];
  for (const word of text.split(' ')) {
    const last = lines[lines.length - 1];
    if (last !== undefined && (last + ' ' + word).length <= maxChars) lines[lines.length - 1] = last + ' ' + word;
    else lines.push(word);
  }
  const out = lines.slice(0, maxLines).map(l => l.length > maxChars ? l.slice(0, maxChars - 1) + '…' : l);
  if (lines.length > maxLines) out[maxLines - 1] = out[maxLines - 1].replace(/…?$/, '…');
  return out;
}

// A map's name without the words every map in this location shares ("Mt Moon 1F" -> "1F").
function shortName(i, idx) {
  const split = idx.map(j => mapLabel(j).split(' '));
  let n = 0;
  while (split.every(w => w.length > n + 1 && w[n] === split[0][n])) n++;
  return split[idx.indexOf(i)].slice(n).join(' ');
}
function locByRef(region, li) { return (region === 'kanto' ? KANTO : SEVII)[+li]; }

function detailsHtml(loc) {
  const [label] = loc;
  const idx = locationIndices(loc);
  let html = `<h3>${esc(/^\d+$/.test(label) ? 'Route ' + label : label)}</h3>`;
  if (!idx.length) return html + '<p class="note">No wild Pokémon here. Add some in the editor with "Add map".</p>';
  // Floors/rooms with identical tables are shown once.
  const seen = new Map();
  for (const i of idx) {
    const lines = encounterLines(data.maps[i]);
    const key = JSON.stringify(lines);
    if (!seen.has(key)) seen.set(key, { names: [], lines, first: i });
    seen.get(key).names.push(i);
  }
  for (const { names, lines, first } of seen.values()) {
    if (idx.length > 1) html += `<div class="ovFloor">${names.map(i => esc(shortName(i, idx))).join(', ')}</div>`;
    if (!lines.length) html += '<p class="note">Nothing with the current filters.</p>';
    for (const line of lines) {
      html += `<div class="ovMethod">${esc(line.method)}</div><table class="ovTable">`;
      for (const r of line.list) {
        const hl = (ovSpecies || ovType) && speciesMatches(r.species);
        html += `<tr class="${hl ? 'hl' : ''}"><td>${esc(speciesLabel(r.species))}</td><td>${typesHtml(r.species)}</td><td class="pct">${r.pct}%</td><td class="lv">Lv ${r.min === r.max ? r.min : r.min + '–' + r.max}</td></tr>`;
      }
      html += '</table>';
    }
    html += `<button class="link" data-edit="${first}">Edit ${esc(mapLabel(first))} →</button>`;
  }
  return html;
}

function resultsHtml() {
  if (!ovSpecies && !ovType) return '<p class="note">Hover a location to see its Pokémon, or click it to keep it here. Pick a Pokémon or a type above to light up where it appears.</p>';
  const rows = [];
  for (const [region, locs] of [['kanto', KANTO], ['sevii', SEVII]]) locs.forEach((loc, li) => {
    const score = locationScore(locationIndices(loc));
    if (score > 0) rows.push([loc, region, li, score]);
  });
  const extra = unplacedIndices().filter(i => locationScore([i]) > 0);
  const what = ovSpecies ? speciesLabel(ovSpecies) + (ovType ? ` (${ovType} only)` : '') : ovType + '-type Pokémon';
  if (!rows.length && !extra.length) return `<p class="note">${esc(what)} doesn't appear anywhere${ovTime !== D ? ' at this time' : ''}.</p>`;
  rows.sort((a, b) => b[3] - a[3]);
  let html = `<h3>${esc(what)}</h3><p class="note">Found in ${rows.length + extra.length} place${rows.length + extra.length === 1 ? '' : 's'}. The % is the best chance with one method.</p><table class="ovTable">`;
  for (const [loc, region, li, score] of rows) html += `<tr class="ovRow" data-region="${region}" data-loc="${li}"><td>${esc(/^\d+$/.test(loc[0]) ? 'Route ' + loc[0] : loc[0])}</td><td class="pct">${score}%</td></tr>`;
  for (const i of extra) html += `<tr><td><button class="link" data-edit="${i}">${esc(mapLabel(i))}</button></td><td class="pct">${locationScore([i])}%</td></tr>`;
  return html + '</table>';
}

function renderOverview() {
  const el = $('ovMaps');
  el.innerHTML = renderRegion('Kanto', KANTO, 'kanto') + renderRegion('Sevii Islands', SEVII, 'sevii');
  const extra = unplacedIndices();
  if (extra.length) el.innerHTML += `<p class="note">Also has wild Pokémon (not on this map): ${extra.map(i => `<button class="link" data-edit="${i}">${esc(mapLabel(i))}</button>`).join(' ')}</p>`;
  showPanel();
}
function showPanel(hoverLoc) {
  const panel = $('ovPanel');
  if (hoverLoc) panel.innerHTML = detailsHtml(hoverLoc);
  else if (ovPinned) panel.innerHTML = detailsHtml(locByRef(ovPinned[0], ovPinned[1])) + `<p><button class="link" data-unpin="1">← Back${ovSpecies || ovType ? ' to results' : ''}</button></p>`;
  else panel.innerHTML = resultsHtml();
}

function setMode(mode) {
  root.classList.toggle('overviewMode', mode === 'overview');
  $('modeEdit').classList.toggle('sel', mode !== 'overview');
  $('modeOverview').classList.toggle('sel', mode === 'overview');
  if (mode === 'overview') renderOverview(); else render();
}

function initOverview() {
  $('modeEdit').addEventListener('click', () => setMode('edit'));
  $('modeOverview').addEventListener('click', () => setMode('overview'));
  const types = App.common.types.slice().sort();
  $('ovType').innerHTML = '<option value="">Any type</option>' + types.map(t => `<option>${t}</option>`).join('');
  $('ovSpecies').addEventListener('input', e => {
    const v = e.target.value.trim();
    const id = parseSpecies(v);
    e.target.classList.toggle('bad', !!v && !id);
    if (id || !v) { ovSpecies = id; ovPinned = null; renderOverview(); }
  });
  $('ovType').addEventListener('change', e => { ovType = e.target.value; ovPinned = null; renderOverview(); });
  $('ovTime').addEventListener('change', e => { ovTime = e.target.value; renderOverview(); });
  root.querySelectorAll('.ovKind').forEach(cb => cb.addEventListener('change', () => { cb.checked ? ovKinds.add(cb.value) : ovKinds.delete(cb.value); renderOverview(); }));
  $('ovClear').addEventListener('click', () => { ovSpecies = ''; ovType = ''; ovPinned = null; $('ovSpecies').value = ''; $('ovType').value = ''; renderOverview(); });

  const ov = $('overview');
  ov.addEventListener('mouseover', e => {
    const g = e.target.closest('g.loc, tr.ovRow');
    if (g) showPanelFor(g, true);
  });
  ov.addEventListener('mouseout', e => {
    const g = e.target.closest('g.loc');
    if (g && !g.contains(e.relatedTarget)) showPanel();
  });
  ov.addEventListener('click', e => {
    const edit = e.target.closest('[data-edit]');
    if (edit) { selected = +edit.dataset.edit; time = D; clearRows(); setMode('edit'); root.querySelector('.mapItem.sel')?.scrollIntoView({ block: 'center' }); return; }
    if (e.target.closest('[data-unpin]')) { ovPinned = null; renderOverview(); return; }
    const g = e.target.closest('g.loc, tr.ovRow');
    if (g) { ovPinned = [g.dataset.region, +g.dataset.loc]; renderOverview(); }
  });
}
function showPanelFor(g) {
  // Hovering only previews when nothing is pinned, so a pinned location stays readable.
  if (g.tagName === 'tr' || g.tagName === 'TR') return;
  if (ovPinned) return;
  showPanel(locByRef(g.dataset.region, g.dataset.loc));
}

const LAYOUT = `
  <div class="wildMain">
    <div class="wildBar">
      <div class="segmented"><button id="wild-modeEdit" class="sel">Edit tables</button><button id="wild-modeOverview">Region overview</button></div>
      <label class="version">Game <select id="wild-version"></select></label>
    </div>
    <div class="wildBody">
      <aside>
        <div class="search">
          <input id="wild-search" placeholder="Search maps or Pokémon…" autocomplete="off">
          <div class="hint">Type a Pokémon to see every map it appears on.</div>
        </div>
        <div id="wild-mapList"></div>
        <div class="add">
          <select id="wild-addMapSelect"></select>
          <button id="wild-addMapBtn">Add map</button>
        </div>
      </aside>
      <section id="wild-content"></section>
      <section id="wild-overview">
        <div class="ovBar">
          <input id="wild-ovSpecies" list="speciesList" placeholder="Find a Pokémon…" autocomplete="off">
          <select id="wild-ovType"></select>
          <select id="wild-ovTime"></select>
          <label><input type="checkbox" class="ovKind" value="land" checked> Grass/Cave</label>
          <label><input type="checkbox" class="ovKind" value="water" checked> Surf</label>
          <label><input type="checkbox" class="ovKind" value="rock_smash" checked> Rock Smash</label>
          <label><input type="checkbox" class="ovKind" value="fishing" checked> Fishing</label>
          <button id="wild-ovClear">Clear</button>
        </div>
        <div class="ovBody">
          <div id="wild-ovMaps"></div>
          <div id="wild-ovPanel"></div>
        </div>
      </section>
    </div>
  </div>`;

App.register({
  id: 'wild',
  async init(el) {
    root = el;
    const [m, d] = await Promise.all([App.api('wild', 'meta'), App.api('wild', 'data')]);
    if (!m.ok || !d.ok) throw new Error(((m.body.errors || d.body.errors) || ['Could not load the wild data']).join('; '));
    meta = m.body; all = d.body; D = meta.defaultTime; time = ovTime = D;
    version = meta.versions[0]; data = all[version];
    root.innerHTML = LAYOUT;
    $('version').innerHTML = meta.versions.map(v => `<option>${esc(v)}</option>`).join('');
    $('version').addEventListener('change', e => setVersion(e.target.value));
    $('ovTime').innerHTML = meta.times.map(t => `<option value="${t}">${esc(timeLabel(t))}</option>`).join('');
    renderAddSelect(); initOverview();
    $('mapList').addEventListener('click', onClick);
    $('content').addEventListener('click', onClick);
    $('content').addEventListener('change', onChange);
    $('addMapBtn').addEventListener('click', addMap);
    $('search').addEventListener('input', e => { searchText = e.target.value; renderList(); });
  },
  show() { if (root.classList.contains('overviewMode')) renderOverview(); else render(); },
  isDirty: () => dirty,
  save,
});
})();
