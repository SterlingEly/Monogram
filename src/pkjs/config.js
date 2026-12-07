// ============================================================
// MONOGRAM -- settings page (built on the phone, shown as a data: URL)
//
// buildUrl(platform, currentSettings) returns the whole page (HTML, CSS and script) as a data: URL, so it needs no
// web hosting and works offline.
//   platform:        the SDK platform name ('basalt', 'diorite', ...), or '' when the phone can't say (the page then
//                    shows the color settings)
//   currentSettings: the last saved settings object (colors as 0xRRGGBB integers, toggles 0/1), or null
// The layout, controls and color picker come from settings_kit.js, which Radium 2, TallBoy and Bar Graph 2 share,
// so the faces' settings pages look and work alike. This file holds what is Monogram's own: its presets (the
// shared 32, mapped onto its colors), its 12 color slots in a cascade (one swatch can set a whole group:
// Lit -> Time Ticks -> Hours), the outer ring, the step goal and its theme.
// Save sends all 15 keys back. The key names in save() must match package.json and main.c exactly.
// ============================================================
var K = require('./settings_kit');

// ------------------------------------------------------------
// PRESETS: the 32 shared themes in settings_kit.js (THEMES), the same set every face offers, in four rows (Dark,
// Light, Color, Special). Index 3 is Monogram's own Classic (its default look, DEFAULT_COLORS below) in place of
// the kit's. The theme fields map onto Monogram's 12 color slots:
//   bg, obg                    -- background, overlay background
//   timeText = tt              -- white on dark themes, black on light ones
//   dateText                   -- the theme's info-line shade (l2, else l1), when it reads on bg at 3:1; else tt
//   litH/litM/litB/litS        -- lit ticks and ring (hours, minutes, battery, steps)
//   dimH/dimM/dimB/dimS        -- unlit ticks and ring
// ------------------------------------------------------------
function lum(hex) {   // relative luminance of '#rrggbb' (WCAG)
  var n = parseInt(hex.slice(1), 16), c = [n >> 16 & 255, n >> 8 & 255, n & 255].map(function(v) {
    v /= 255; return v <= 0.03928 ? v / 12.92 : Math.pow((v + 0.055) / 1.055, 2.4);
  });
  return 0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2];
}
function contrast(a, b) { var x = lum(a), y = lum(b); return (Math.max(x, y) + 0.05) / (Math.min(x, y) + 0.05); }
function readable(bg) {   // the first color that reads on bg at 3:1 or more; the last is the fallback
  for (var i = 1; i < arguments.length - 1; i++) if (contrast(arguments[i], bg) >= 3) return arguments[i];
  return arguments[arguments.length - 1];
}
var presets = K.THEMES.map(function(t, i) {
  if (i === 3) return { label: 'Classic', bg: '#000000', obg: '#000000', timeText: '#ffffff', dateText: '#aaaaaa',
                        litH: '#ffffff', litM: '#aaaaaa', litB: '#ffffff', litS: '#ffffff',
                        dimH: '#555555', dimM: '#555555', dimB: '#555555', dimS: '#555555' };
  return { label: t.label, bg: t.bg, obg: t.obg, timeText: t.tt, dateText: readable(t.bg, t.l2, t.l1, t.tt),
           litH: t.lH, litM: t.lM, litB: t.lB, litS: t.lS, dimH: t.dH, dimM: t.dM, dimB: t.dB, dimS: t.dS };
});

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
    var presetRows = K.THEME_ROWS.map(function(label, r) {
      return { label: label, presets: presets.slice(r * 8, r * 8 + 8).map(function(p) {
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
          : K.section('Display', K.caption('Theme') + K.radios('inv', [{ label: 'White on black', value: 0 }, { label: 'Black on white', value: 1 }], invert)))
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
      +   's.InvertBW=document.querySelector(\'input[name="inv"]\')?rad("inv"):SAVED_INVERT;'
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
