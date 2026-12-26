/* Play it, Cat! - SPACE CAT pages: four fixed space-cat / synthwave designs (Play it, Cat!'s cat and collar exactly as before).
 * None of them follow the music - the only motion is slow ambient drift - and none of them show any controls.
 *   1 OUTRUN HIGHWAY  cruising toward the striped sun, the back of the cat's head in the rear window
 *   2 NEON BOOTH      the cat at the decks in front of a neon skyline, records turning, a slow light chase
 *   3 PALM BEACH      sunset over the sea, palms swaying, the cat on the sand watching it
 *   4 VAPOR PLAZA     vaporwave: the cat as a statue on a column, checkerboard floor, big sun, a slow VHS tracking line */
/* PS_STYLES: generated into common/names_gen.js by tools/gen.py */
var PS_CITY = [[0, 9, 6], [7, 14, 5], [13, 7, 4], [18, 18, 7], [26, 11, 5], [32, 22, 6], [39, 13, 5], [45, 8, 4],
               [50, 16, 6], [57, 25, 5], [63, 12, 6], [70, 19, 5], [76, 9, 4], [81, 15, 6], [88, 21, 7], [96, 10, 5], [102, 17, 6], [109, 12, 5], [115, 24, 6], [122, 14, 6]];
var PS_PEAKS = [[0, 0], [0.08, 5], [0.17, 2], [0.27, 8], [0.36, 3], [0.42, 6], [0.5, 1], [0.58, 7], [0.66, 3], [0.75, 9], [0.84, 4], [0.92, 6], [1, 1]];
/* the playing step of Play it, Cat! (set by the UI's poll; off when Move is stopped) */
var PC_SEQ = { on: false, step: 0, stepMs: 125, at: 0 };
function psFrame(now) { return fsBlink(now + 1300) ? "blink" : "norm"; }
/* 1 - OUTRUN HIGHWAY (constant cruising speed) */
function pcScene1(now, v) {
    var W = FS.W, H = FS.H, t = now / 1000, cx = Math.round(W / 2), hy = Math.round(H * 0.40);
    fsStarField(t, hy - 3, 70);
    fsSun(cx, hy - 1, Math.round(H * 0.26), t * 1.2);
    fsRidge(hy, PS_PEAKS, H / 64);
    fsRect(0, hy, W, 1, 1);
    var road = t * 1.6;
    fsLine(cx - 2, hy + 1, Math.round(W * 0.04), H - 1, 1); fsLine(cx + 2, hy + 1, Math.round(W * 0.96), H - 1, 1);
    for (var k = 0; k < 4; k++) {
        var p = ((k + road) % 4) / 4, p2 = ((k + road + 0.45) % 4) / 4;
        if (p2 < p) continue;
        var ya = hy + 1 + Math.round(p * p * (H - hy - 2)), yb = hy + 1 + Math.round(p2 * p2 * (H - hy - 2));
        fsRect(cx, ya, 1 + Math.round(p * 2), Math.max(1, yb - ya), 1);
    }
    for (var q = 0; q < 3; q++) { var pp = ((q + road * 0.75) % 3) / 3, yy = hy + 1 + Math.round(pp * pp * (H - hy - 2)), off = 3 + pp * pp * W * 0.5;
        fsRect(Math.round(cx - off) - 2, yy - Math.round(pp * 4), 1, 1 + Math.round(pp * 4), 1); fsRect(Math.round(cx + off) + 2, yy - Math.round(pp * 4), 1, 1 + Math.round(pp * 4), 1); }
    /* the car from behind: the back of the cat's head in the rear window, collar showing, SCHWUNG plate */
    var S = SPR.DJS, catTop = hy + Math.max(4, Math.round(H * 0.10)), cw = Math.max(40, Math.round(W * 0.36)), carX = cx - Math.round(cw / 2);
    var carY = Math.min(catTop + 19, H - 12), ch = H - carY - 2;
    fsRect(cx - 14, catTop - 1, 29, carY - catTop + 1, 0);
    fsLine(cx - 14, carY, cx - 10, catTop - 1, 1); fsLine(cx + 14, carY, cx + 10, catTop - 1, 1); fsLine(cx - 10, catTop - 1, cx + 10, catTop - 1, 1);
    fsSprite(S, "back", cx - ((S.w - 1) >> 1), catTop + 1, true);
    fsRect(carX, carY, cw, ch, 0); fsRect(carX, carY, cw, 1, 1); fsLine(carX, carY, carX, carY + ch - 1, 1); fsLine(carX + cw - 1, carY, carX + cw - 1, carY + ch - 1, 1);
    var plate = "SCHWUNG", pw = fsTextW(plate) + 4, tl = Math.max(2, Math.floor((cw - 4 - pw) / 2) - 1), ty = carY + 2;
    for (var r = 0; r < 2; r++) { fsRect(carX + 2, ty + r * 2, tl, 1, 1); fsRect(carX + cw - 2 - tl, ty + r * 2, tl, 1, 1); }
    fsRect(cx - Math.floor(pw / 2), ty, pw, 7, 1); fsText(cx - Math.floor(pw / 2) + 2, ty + 1, plate, 0);
    fsRect(carX + 1, carY + ch - 1, cw - 2, 1, 1);
    fsRect(carX + 3, carY + ch, 7, 2, 1); fsRect(carX + cw - 10, carY + ch, 7, 2, 1);
}
/* 2 - NEON BOOTH */
function pcScene2(now, v) {
    var W = FS.W, H = FS.H, t = now / 1000, S = SPR.DJ, hy = Math.round(H * 0.50);
    fsStarField(t, hy - 3, 60);
    fsSun(Math.round(W / 2), hy - 1, Math.round(H * 0.30), t * 1.2);
    for (var i = 0; i < PS_CITY.length; i++) {
        var b = PS_CITY[i], bx = Math.round(b[0] * W / 128), bw = Math.max(3, Math.round(b[2] * W / 128)), bh = Math.round(b[1] * H / 96);
        if (bx + bw > W * 0.36 && bx < W * 0.64) continue;
        fsRect(bx, hy - bh, bw, bh, 0); fsLine(bx, hy - bh, bx + bw - 1, hy - bh, 1); fsLine(bx, hy - bh, bx, hy - 1, 1);
        for (var wy = hy - bh + 2; wy < hy - 1; wy += 3) for (var wx = bx + 2; wx < bx + bw - 1; wx += 2)
            if (Math.sin(t * 0.35 + wx * 1.7 + wy * 2.3) > 0.55) fsPx(wx, wy, 1);
    }
    fsRect(0, hy, W, 1, 1);
    var catX = Math.round(W / 2 - S.w / 2), boothY = H - Math.max(10, Math.round(H * 0.22)), catY = boothY - S.h + 2;
    fsSprite(S, psFrame(now), catX, catY, true);
    fsRect(2, boothY, W - 4, H - boothY, 0); fsRect(2, boothY, W - 4, 1, 1); fsLine(2, boothY, 2, H - 1, 1); fsLine(W - 3, boothY, W - 3, H - 1, 1);
    var dr = Math.max(3, Math.round((H - boothY) * 0.30)), spin = t * 3.5;     /* records turn at a steady 33-ish rpm feel */
    for (var d = 0; d < 2; d++) {
        var dx = d === 0 ? Math.round(W * 0.14) : Math.round(W * 0.86), dy = boothY + dr + 2;
        fsEllipse(dx, dy, dr + 2, dr, 1, false); fsPx(dx, dy, 1);
        var ang = spin * (d === 0 ? 1 : -1);
        fsLine(dx, dy, dx + Math.round(Math.cos(ang) * (dr + 1)), dy + Math.round(Math.sin(ang) * (dr - 1)), 1);
    }
    var ly = H - 3, lw = Math.max(2, Math.floor((W * 0.5 - 15) / 16)), lx0 = Math.round(W / 2 - (16 * (lw + 1)) / 2), chase = Math.floor(t * 2.5) % 16;
    if (PC_SEQ.on) {                 /* b4: while Move plays, the 16 lights run with Play it, Cat!'s own step, at Move's tempo */
        var ahead = Math.floor(Math.max(0, now - PC_SEQ.at) / Math.max(20, PC_SEQ.stepMs));
        chase = (PC_SEQ.step + Math.min(ahead, 4)) % 16;                  /* between polls: step on by the clock, never far */
    }
    for (var k = 0; k < 16; k++) {                                      /* the step light; stopped: a slow idle chase */
        var x = lx0 + k * (lw + 1);
        if (k === chase) fsRect(x, ly - 1, lw, 3, 1);
        else if (k % 4 === 0) fsRect(x, ly, lw, 1, 1); else fsPx(x + Math.floor(lw / 2), ly, 1);
    }
    fsRect(catX + 4, boothY - 2, 5, 2, 1); fsRect(catX + S.w - 9, boothY - 2, 5, 2, 1);
}
/* 3 - PALM BEACH */
function pcScene3(now, v) {
    var W = FS.W, H = FS.H, t = now / 1000, hy = Math.round(H * 0.47), sunX = Math.round(W * 0.42), sunR = Math.round(H * 0.27);
    fsStarField(t, hy - 3, 45, sunX - sunR - 2, sunX + sunR + 2);
    fsSun(sunX, hy - 1, sunR, 0);
    fsRect(0, hy, W, 1, 1);
    /* sea: the sun's reflection as shimmering dashes that narrow toward us, plus a few slow swells */
    var beachY = H - Math.max(7, Math.round(H * 0.17));
    for (var y = hy + 2; y < beachY - 1; y += 2) {
        var d = (y - hy) / Math.max(1, beachY - hy), half = Math.round(sunR * (1 - d * 0.55));
        for (var x = -half; x <= half; x += 3) if (Math.sin(t * 1.4 + x * 0.9 + y * 1.3) > -0.2) fsRect(sunX + x, y, 2, 1, 1);
        if (((y - hy) >> 1) % 3 === 1) for (var sx = 0; sx < W; sx += 9) { var wx = (sx + t * 3 * (1 + d)) % W; if (Math.abs(wx - sunX) > half + 3) fsRect(wx, y, 3, 1, 1); }
    }
    /* sand: a soft dotted shore line */
    fsRect(0, beachY, W, H - beachY, 0);
    for (var bx = 0; bx < W; bx++) fsPx(bx, beachY + Math.round(Math.sin(bx * 0.12) * 0.8), 1);
    for (var gx = 3; gx < W; gx += 7) for (var gy = beachY + 3; gy < H; gy += 3) fsPx(gx + (gy % 2) * 3, gy, 1);
    var sway = Math.sin(t * 0.6) * 1.5;
    fsPalm(Math.round(W * 0.05), H - 1, Math.round(H * 0.78), 1, sway);
    fsPalm(Math.round(W * 0.95), H - 1, Math.round(H * 0.66), -1, -sway * 0.8);
    var S = SPR.DJS;                                                      /* the cat on the sand, watching the sunset */
    fsSprite(S, psFrame(now), Math.round(W * 0.68), H - S.h, true);
}
/* 4 - VAPOR PLAZA */
function pcScene4(now, v) {
    var W = FS.W, H = FS.H, t = now / 1000, cx = Math.round(W / 2), hy = Math.round(H * 0.55);
    fsStarField(t, hy - 3, 40);
    fsSun(cx, hy - 1, Math.round(H * 0.42), 0);
    /* checkerboard floor in perspective, gliding toward us very slowly. Rows are bands of constant depth (so the far rows stay
       readable instead of shimmering); the first row below the horizon is a plain line. */
    var scroll = (t * 0.35) % 2;
    for (var y = hy + 2; y < H; y++) {
        var dpt = y - hy, z = 36 / dpt + scroll, row = Math.floor(z) & 1, tile = dpt * 0.9;
        if (dpt < 3) continue;
        for (var c = -Math.ceil(cx / tile) - 1; c * tile + cx < W; c++) {
            if (((c + row) & 1) === 0) continue;
            var x0 = Math.round(cx + c * tile), x1 = Math.round(cx + (c + 1) * tile);
            if (x1 > 0 && x0 < W) fsRect(x0, y, x1 - x0, 1, 1);
        }
    }
    fsRect(0, hy, W, 1, 1);
    /* two columns */
    function column(x, top, w) {
        fsRect(x - 1, top - 2, w + 2, 2, 1); fsRect(x, top, w, hy - top, 0);
        fsLine(x, top, x, hy, 1); fsLine(x + w - 1, top, x + w - 1, hy, 1);
        for (var f = x + 2; f < x + w - 2; f += 2) fsLine(f, top + 2, f, hy - 2, 1);
        fsRect(x - 1, hy - 2, w + 2, 2, 1);
    }
    column(Math.round(W * 0.08), Math.round(H * 0.18), 7);
    column(Math.round(W * 0.86), Math.round(H * 0.18), 7);
    /* the statue: the cat on a plinth, centre stage */
    var S = SPR.DJ, pw = S.w + 4, plinthTop = H - Math.max(8, Math.round(H * 0.18));
    fsRect(cx - Math.round(pw / 2), plinthTop, pw, H - plinthTop, 0);
    fsRect(cx - Math.round(pw / 2) - 1, plinthTop, pw + 2, 2, 1);
    fsLine(cx - Math.round(pw / 2), plinthTop, cx - Math.round(pw / 2), H - 1, 1); fsLine(cx + Math.round(pw / 2) - 1, plinthTop, cx + Math.round(pw / 2) - 1, H - 1, 1);
    fsSprite(S, psFrame(now), cx - Math.round(S.w / 2), plinthTop - S.h + 3, true);
    /* a slow VHS tracking line rolls down the picture every few seconds */
    var ph = (now % 6000) / 1600;
    if (ph < 1) { var ty = Math.round(ph * (H + 4)) - 2; for (var tx = 0; tx < W; tx += 1) if (((tx * 7 + Math.floor(now / 90)) % 5) < 3) fsPx(tx, ty, ((tx >> 2) & 1)); }
}
var PC_SCENES = [pcScene1, pcScene2, pcScene3, pcScene4];
