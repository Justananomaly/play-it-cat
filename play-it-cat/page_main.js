/* Play it, Cat! four SPACE CAT pages, one fixed design each (no controls, nothing follows the music) */
function pcPage(now, v, i) { PC_SCENES[Math.max(0, Math.min(3, (i || 1) - 1))](now, v); }
(function () {
    var names = ["Outrun Highway", "Neon Booth", "Palm Beach", "Vapor Plaza"];
    for (var i = 0; i < 4; i++) (function (n) {
        fsRegisterPage("pcat" + n, function (now, v) { pcPage(now, v, n); }, "pc_screen" + n, "play-it-cat", ["style"], "style", "kit", names[n - 1]);
    })(i + 1);
})();
