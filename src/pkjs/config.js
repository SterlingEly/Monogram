// ============================================================
// MONOGRAM -- settings page (built on the phone, shown as a data: URL)
//
// buildUrl(platform, currentSettings) returns the whole page (HTML, CSS and script) as a data: URL, so it needs no
// web hosting and works offline.
//   platform:        the SDK platform name ('basalt', 'diorite', ...), or '' when the phone can't say (the page then
//                    shows the color settings)
//   currentSettings: the last saved settings object (colors as 0xRRGGBB integers, toggles 0/1), or null
// The layout, controls and color picker come from settings_kit.js, which Radium 2, TallBoy and Bar Graph 2 share,
// so the faces' settings pages look and work alike. This file holds what is Monogram's own: its 24 presets, its
// 12 color slots in a cascade (one swatch can set a whole group: Lit -> Time Ticks -> Hours), the outer ring, the
// step goal and its theme.
// Save sends all 15 keys back. The key names in save() must match package.json and main.c exactly.
// ============================================================
var K = require('./settings_kit');

// ------------------------------------------------------------
// PRESETS. All 12 color slots per preset:
//   bg, obg                    -- base (background, overlay background)
//   timeText, dateText         -- text
//   litH, litM, litB, litS     -- lit (hours, minutes, battery, steps)
//   dimH, dimM, dimB, dimS     -- unlit (hours, minutes, battery, steps)
// Cohesive monochromatic or analogous palettes, no rainbows, since the tick ring is a background element here.
// (To be narrowed with the other faces' color schemes.)
// ------------------------------------------------------------
function p(label, bg, obg, tt, dt, lH, lM, lB, lS, dH, dM, dB, dS) {
  return { label:label, bg:bg, obg:obg, timeText:tt, dateText:dt,
           litH:lH, litM:lM, litB:lB, litS:lS,
           dimH:dH, dimM:dM, dimB:dB, dimS:dS };
}

var presets = [
  // ---- DARK (8): monochromatic / analogous on black ----
  p('Ember',     '#000000','#000000','#ffffff','#aaaaaa', '#ff5500','#ff5500','#ff5500','#ff5500', '#555555','#555555','#555555','#555555'),
  p('Cobalt',    '#000000','#000000','#ffffff','#aaaaaa', '#0055ff','#0055ff','#0055ff','#0055ff', '#555555','#555555','#555555','#555555'),
  p('Jade',      '#000000','#000000','#ffffff','#aaaaaa', '#00aa55','#00aa55','#00aa55','#00aa55', '#555555','#555555','#555555','#555555'),
  p('Slate',     '#000000','#000000','#ffffff','#aaaaaa', '#ffffff','#aaaaaa','#aaaaaa','#aaaaaa', '#555555','#555555','#555555','#555555'),
  p('Crimson',   '#000000','#000000','#ffffff','#aa5555', '#ff5555','#ff5555','#ff5555','#ff5555', '#550000','#550000','#550000','#550000'),
  p('Ocean',     '#000000','#000000','#ffffff','#0055aa', '#00aaff','#00aaff','#00aaff','#00aaff', '#0055aa','#0055aa','#0055aa','#0055aa'),
  p('Volt',      '#000000','#000000','#ffffff','#aaaa55', '#ffff00','#ffff00','#ffff00','#ffff00', '#555500','#555500','#555500','#555500'),
  p('Dusk',      '#000000','#000000','#ffffff','#aa00aa', '#ff55ff','#ff55ff','#ff55ff','#ff55ff', '#550055','#550055','#550055','#550055'),
  // ---- LIGHT (8): white/light backgrounds ----
  p('Paper',     '#ffffff','#ffffff','#000000','#555555', '#000000','#000000','#000000','#000000', '#aaaaaa','#aaaaaa','#aaaaaa','#aaaaaa'),
  p('Mint',      '#ffffff','#ffffff','#000000','#005500', '#005500','#005500','#005500','#005500', '#aaffaa','#aaffaa','#aaffaa','#aaffaa'),
  p('Rose',      '#ffffff','#ffffff','#550000','#550000', '#550000','#550000','#550000','#550000', '#ffaaaa','#ffaaaa','#ffaaaa','#ffaaaa'),
  p('Sky',       '#ffffff','#ffffff','#000000','#0000aa', '#0000aa','#0000aa','#0000aa','#0000aa', '#aaaaff','#aaaaff','#aaaaff','#aaaaff'),
  p('Sapphire',  '#ffffff','#ffffff','#000000','#555555', '#0055aa','#0055aa','#0055aa','#0055aa', '#aaaaaa','#aaaaaa','#aaaaaa','#aaaaaa'),
  p('Ruby',      '#ffffff','#ffffff','#000000','#555555', '#aa0000','#aa0000','#aa0000','#aa0000', '#aaaaaa','#aaaaaa','#aaaaaa','#aaaaaa'),
  p('Sepia',     '#ffffaa','#ffffaa','#000000','#aa5500', '#550000','#550000','#550000','#550000', '#ffaa55','#ffaa55','#ffaa55','#ffaa55'),
  p('Ash',       '#555555','#555555','#ffffff','#ffffff', '#ffffff','#ffffff','#ffffff','#ffffff', '#aaaaaa','#aaaaaa','#aaaaaa','#aaaaaa'),
  // ---- COLOR (8): saturated backgrounds ----
  p('Teal',      '#00aaaa','#00aaaa','#ffffff','#ffffff', '#ffffff','#ffffff','#ffffff','#ffffff', '#005555','#005555','#005555','#005555'),
  p('Flame',     '#ff5500','#ff5500','#ffffff','#ffffff', '#ffffff','#ffffff','#ffffff','#ffffff', '#aa5500','#aa5500','#aa5500','#aa5500'),
  p('Plum',      '#550055','#550055','#ffffff','#ff55ff', '#ff55ff','#ff55ff','#ff55ff','#ff55ff', '#aa00aa','#aa00aa','#aa00aa','#aa00aa'),
  p('Forest',    '#005500','#005500','#ffffff','#55ff00', '#55ff00','#55ff00','#55ff00','#55ff00', '#55aa00','#55aa00','#55aa00','#55aa00'),
  p('Midnight',  '#0000aa','#0000aa','#aaaaff','#aaaaff', '#00ffff','#aaaaff','#00aaff','#aaaaff', '#0055aa','#0055aa','#0055aa','#0055aa'),
  p('Cinnabar',  '#550000','#550000','#ffffff','#ffaa55', '#ffaa55','#ff5500','#ffaa00','#ff5500', '#aa0000','#aa0000','#aa5500','#aa0000'),
  p('Horizon',   '#000000','#0000aa','#ffaa55','#aaaaaa', '#0055ff','#ff5500','#0055aa','#aa5500', '#0000aa','#550000','#0000aa','#550000'),
  p('Solar',     '#000000','#000000','#ffffff','#ffaa00', '#ff5500','#ffaa00','#ffaa00','#aaff00', '#550000','#555500','#555500','#005500'),
];

// The page's starting colors, before the saved settings. DateTextColor starts at #aaaaaa here but defaults to white
// on the watch (an open item in PROJECT_CONTEXT.md).
var DEFAULT_COLORS = {
  BackgroundColor: '#000000', OverlayBgColor: '#000000', TimeTextColor: '#ffffff', DateTextColor: '#aaaaaa',
  LitHourColor: '#ffffff', LitMinuteColor: '#aaaaaa', LitBatteryColor: '#ffffff', LitStepsColor: '#ffffff',
  DimHourColor: '#555555', DimMinuteColor: '#555555', DimBatteryColor: '#555555', DimStepsColor: '#555555'
};

module.exports = {
  buildUrl: function(platform, currentSettings) {
    var color = K.isColor(platform);
    var cur = (currentSettings && typeof currentSettings === 'object') ? currentSettings : {};
    function has(k) { return Object.prototype.hasOwnProperty.call(cur, k); }

    // Saved colors come back as integers; the page works in '#rrggbb'.
    var colors = {}, k;
    for (k in DEFAULT_COLORS) colors[k] = (has(k) && typeof cur[k] === 'number') ? K.intToHex(cur[k]) : DEFAULT_COLORS[k];
    var invert = has('InvertBW') ? (cur.InvertBW ? 1 : 0) : 0;
    var showRing = has('ShowRing') ? (cur.ShowRing ? 1 : 0) : 1;
    var stepGoal = has('StepGoal') ? (parseInt(cur.StepGoal, 10) || 10000) : 10000;

    // ----------------------------------------------------------------
    // PRESETS and COLORS (color watches). Each preset button shows its background, its hour and minute colors as
    // the pip, and its minute color as the edge. The tree: Text, Lit, Unlit, Base; a row with a swatch and children
    // sets all its children (CASCADE below).
    // ----------------------------------------------------------------
    var presetRows = [
      { label: 'Dark',  presets: presets.slice(0, 8) },
      { label: 'Light', presets: presets.slice(8, 16) },
      { label: 'Color', presets: presets.slice(16, 24) }
    ].map(function(row) {
      return { label: row.label, presets: row.presets.map(function(p) {
        return { label: p.label, bg: p.bg, edge: p.litM, text: p.timeText,
                 pip: p.litH === p.litM ? p.litH : 'linear-gradient(90deg,' + p.litH + ' 50%,' + p.litM + ' 50%)' };
      }) };
    });
    var colorTree = K.tree([
      { id: 'text', label: 'Text', key: 'TextAll', kids: [
        { label: 'Time', key: 'TimeTextColor' }, { label: 'Date & Day', key: 'DateTextColor' }] },
      { id: 'lit', label: 'Lit', key: 'LitAll', kids: [
        { id: 'litticks', label: 'Time Ticks', key: 'LitTicks', kids: [
          { label: 'Hours', key: 'LitHourColor' }, { label: 'Minutes', key: 'LitMinuteColor' }] },
        { id: 'litring', label: 'Outer Ring', key: 'LitRing', kids: [
          { label: 'Battery', key: 'LitBatteryColor' }, { label: 'Steps', key: 'LitStepsColor' }] }] },
      { id: 'dim', label: 'Unlit', key: 'DimAll', kids: [
        { id: 'dimticks', label: 'Time Ticks', key: 'DimTicks', kids: [
          { label: 'Hours', key: 'DimHourColor' }, { label: 'Minutes', key: 'DimMinuteColor' }] },
        { id: 'dimring', label: 'Outer Ring', key: 'DimRing', kids: [
          { label: 'Battery', key: 'DimBatteryColor' }, { label: 'Steps', key: 'DimStepsColor' }] }] },
      { id: 'base', label: 'Base', key: 'BaseAll', kids: [
        { label: 'Background', key: 'BackgroundColor' }, { label: 'Overlay', key: 'OverlayBgColor' }] }
    ]);

    // Shared section order: Presets, Colors (or Display on black & white), the face's own Outer Ring, Health.
    var body = K.header('Monogram')
      + (color
          ? K.section('Presets', K.presetGrid(presetRows)) + K.section('Colors', colorTree)
          : K.section('Display', K.toggle('InvertBW', 'Black on white', invert)))
      + K.section('Outer Ring', K.toggle('ShowRing', 'Show battery & steps ring', showRing))
      + K.section('Health', K.slider('StepGoal', 'Daily Step Goal', 1000, 30000, 500, stepGoal));

    // Page script. Invert is sent back as saved on color watches, where the page doesn't show it.
    var script = 'var SAVED_INVERT=' + invert + ',PRESETS=' + JSON.stringify(presets) + ';'
      + 'COLORS=' + JSON.stringify(colors) + ';'
      + 'CASCADE={LitAll:["LitHourColor","LitMinuteColor","LitBatteryColor","LitStepsColor"],'
      +   'LitTicks:["LitHourColor","LitMinuteColor"],LitRing:["LitBatteryColor","LitStepsColor"],'
      +   'DimAll:["DimHourColor","DimMinuteColor","DimBatteryColor","DimStepsColor"],'
      +   'DimTicks:["DimHourColor","DimMinuteColor"],DimRing:["DimBatteryColor","DimStepsColor"],'
      +   'TextAll:["TimeTextColor","DateTextColor"],BaseAll:["BackgroundColor","OverlayBgColor"]};'
      + 'LABELS={LitAll:"Lit",LitTicks:"Time Ticks",LitRing:"Outer Ring",DimAll:"Unlit",DimTicks:"Time Ticks",'
      +   'DimRing:"Outer Ring",TextAll:"Text",BaseAll:"Base"};'
      // The "set all" swatches show the colors they hold: split in two, or in quarters.
      + 'function onColors(){var c=COLORS;'
      +   'K.split("LitTicks",c.LitHourColor,c.LitMinuteColor);K.split("LitRing",c.LitBatteryColor,c.LitStepsColor);'
      +   'K.quad("LitAll",c.LitHourColor,c.LitMinuteColor,c.LitBatteryColor,c.LitStepsColor);'
      +   'K.split("DimTicks",c.DimHourColor,c.DimMinuteColor);K.split("DimRing",c.DimBatteryColor,c.DimStepsColor);'
      +   'K.quad("DimAll",c.DimHourColor,c.DimMinuteColor,c.DimBatteryColor,c.DimStepsColor);'
      +   'K.split("TextAll",c.TimeTextColor,c.DateTextColor);K.split("BaseAll",c.BackgroundColor,c.OverlayBgColor);}'
      + 'function applyPreset(i){var p=PRESETS[i],m={BackgroundColor:p.bg,OverlayBgColor:p.obg,TimeTextColor:p.timeText,'
      +   'DateTextColor:p.dateText,LitHourColor:p.litH,LitMinuteColor:p.litM,LitBatteryColor:p.litB,LitStepsColor:p.litS,'
      +   'DimHourColor:p.dimH,DimMinuteColor:p.dimM,DimBatteryColor:p.dimB,DimStepsColor:p.dimS};'
      +   'for(var k in m)COLORS[k]=m[k];K.paintAll();}'
      // All 15 settings: colors as 0xRRGGBB (main.c reads them with GColorFromHEX), toggles as 1/0.
      + 'function save(){var s={},k;for(k in COLORS)s[k]=K.int(COLORS[k]);'
      +   's.InvertBW=document.getElementById("InvertBW")?tog("InvertBW"):SAVED_INVERT;'
      +   's.ShowRing=tog("ShowRing");s.StepGoal=parseInt(document.getElementById("StepGoal").value,10);K.close(s);}'
      + 'K.paintAll();';

    return K.dataUrl(K.page({
      title: 'Monogram',
      // Monogram's theme: plain white on black, like its default face, with a wide-set, heavy name.
      theme: { accent: '#ffffff', ink: '#000000',
               css: 'h1{font-weight:900;letter-spacing:4px;text-transform:uppercase}' },
      body: body,
      script: script,
      colors: color
    }));
  }
};
