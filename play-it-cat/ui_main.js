/* ---- Play it, Cat! screens ---- */
var MOD = {
    sceneKeys: ["style"],
    scene: function (t, v, i) { pcPage(t, v, i); },
    st: { playing: 0, fill: 0, drop: 0 },
    init: function () { },
    excited: function () { return (MOD.st.fill === 1 || MOD.st.drop === 1) && MOD.st.playing === 1; },
    poll: function () {
        var p = gp("ui_state").split(",");
        if (p.length >= 8) { MOD.st.playing = +p[0]; MOD.st.fill = +p[3]; MOD.st.drop = p.length > 8 ? +p[8] : 0; }
    },
    pageTitle: function (pg) {
        return { MAIN: "PLAY IT, CAT!", GROOVE: "GROOVE", DROPS: "DROPS & SWELL", PARTS: "PARTS & MIDI", SONG: "SONG" }[pg.t] || pg.t;
    },
    footer: function () { return gp("style").toUpperCase(); },
    jogClick: function () {
        if (ui.shift) { sp("fillnow", "On"); ui.popKey = "fillnow"; ui.popUntil = now() + 1000; return; }
        if (PAGES[ui.page].t === "DROPS") { sp("dropnow", "On"); ui.popKey = "dropnow"; ui.popUntil = now() + 1000; return; }
        sp("play", gp("play") === "On" ? "Off" : "On");
        ui.popKey = "play"; ui.popUntil = now() + 900;
    }
};
