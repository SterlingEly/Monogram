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

// Gear icon tapped in the Pebble app: work out whether the watch is
// B&W (the page then hides color pickers and shows the invert toggle)
// and open the page with the saved settings.
Pebble.addEventListener('showConfiguration', function() {
  var platform = 'color';
  try {
    if (Pebble.getActiveWatchInfo) {
      var info = Pebble.getActiveWatchInfo();
      // The B&W watches. gabbro (Pebble Round 2) is color, so it is
      // deliberately not in this list.
      var bwPlatforms = ['aplite', 'diorite', 'flint'];
      platform = (bwPlatforms.indexOf(info.platform) >= 0) ? 'bw' : 'color';
    }
  } catch(e) {}  // older phone apps lack getActiveWatchInfo: assume color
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
