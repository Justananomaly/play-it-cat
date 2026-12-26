/* ---- Play it, Cat! screens ---- */
var MOD = {
    sceneKeys: ["style"],
    scene: function (t, v, i) { pcPage(t, v, i); },
    st: { playing: 0, fill: 0, drop: 0 },
    init: function () { },
    /* Only the NEON BOOTH page needs the live step, so only there is the DSP asked (a read costs ~3 ms in the Shadow UI), at most every
     * 60 ms; between reads the lights step on with the clock (step length in ms is reported by the DSP and follows Move's tempo,
     * Rate and Half Time). */
    pollAt: 0,
    poll: function () {
        var pg = PAGES[ui.page];
        if (!pg || pg.scene !== 2) { PC_SEQ.on = false; return; }
        var t = now(); if (t - MOD.pollAt < 60) return; MOD.pollAt = t;
        var r = ""; try { r = host_module_get_param("ui_state"); } catch (e) { r = ""; }
        var p = String(r || "").split(",");
        if (p.length >= 13 && +p[0] === 1 && +p[11] > 0) { PC_SEQ.on = true; PC_SEQ.step = +p[2]; PC_SEQ.stepMs = +p[11]; PC_SEQ.at = t - (+p[12]); }
        else PC_SEQ.on = false;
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
