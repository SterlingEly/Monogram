// ============================================================
// MONOGRAM — phone side (PebbleKit JS)
//
// Opens the settings page and relays the result to the watch. The page
// itself is built by config.js as a data: URL, so no web hosting is
// needed. The last saved settings are kept in the phone's localStorage
// under 'monogram_settings' (never rename it: users would lose their
// saved choices) and passed back to the page so it opens showing them.
// The message keys sent here must match package.json and main.c.
// ============================================================
var Settings = require('./config');

// Gear icon tapped in the Pebble app: open the page with the watch's
// platform name (the page hides the color pickers and shows Invert on the
// black & white watches) and the saved settings.
Pebble.addEventListener('showConfiguration', function() {
  var platform = '';  // unknown: the page shows the color settings
  try {
    if (Pebble.getActiveWatchInfo) platform = Pebble.getActiveWatchInfo().platform || '';
  } catch(e) {}  // older phone apps lack getActiveWatchInfo
  // A damaged saved copy must not stop the page from opening; fall back
  // to the page defaults instead.
  var saved = null;
  try {
    saved = JSON.parse(localStorage.getItem('monogram_settings') || 'null');
  } catch(e) {
    saved = null;
  }
  Pebble.openURL(Settings.buildUrl(platform, saved));
});

// Page closed. On Save the page returns all 15 settings as URI-encoded
// JSON (colors as 0xRRGGBB integers, toggles 0/1); keep a copy and send
// it to the watch, which saves it there too.
Pebble.addEventListener('webviewclosed', function(e) {
  if (e.response && e.response !== 'CANCELLED') {
    var settings;
    try {
      settings = JSON.parse(decodeURIComponent(e.response));
    } catch(err) {
      console.log('Ignoring unreadable settings response: ' + err);
      return;
    }
    localStorage.setItem('monogram_settings', JSON.stringify(settings));
    Pebble.sendAppMessage(settings, function() {
      console.log('Settings sent successfully');
    }, function(e) {
      console.log('Error sending settings: ' + e.error.message);
    });
  }
});
