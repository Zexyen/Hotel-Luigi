/* Hotel Luigi's look of the settings panel and the first-start screen: the green monitor of the Virtual Boo, as the launcher's
 * (../launcher/ui, ../launcher/launcher_art.h). Affogato's pcmenu.c includes this in place of its own look and draws the rows,
 * tabs and texts with it. Russo One: SIL OFL 1.1, OFL-RussoOne.txt. */
static const unsigned char k_font_head[] = {
#embed "RussoOne-pcmenu.ttf"
};
static stbtt_fontinfo g_f_head;
static int panel_fonts(void) { return stbtt_InitFont(&g_f_head, k_font_head, stbtt_GetFontOffsetForIndex(k_font_head, 0)); }
#define PANEL_HEAD (&g_f_head)
#define PANEL_LABEL(sel) (&g_f_head)
#define PANEL_LEFT 42
#define PANEL_LABEL_X 16
#define PANEL_ROWS_SLIDE 0
static const Rgb C_GLASS = {0x22, 0x9a, 0x1c}, C_GLASS_LO = {0x0c, 0x4a, 0x06}, C_GRID = {0x50, 0xe6, 0x46},
                 C_BEZEL0 = {0x2a, 0x12, 0x70}, C_BEZEL1 = {0x12, 0x06, 0x3a}, C_EDGE = {0x48, 0xe0, 0x3f},
                 C_ON0 = {0x46, 0xe0, 0x3e}, C_ON1 = {0x28, 0xb8, 0x1f}, C_EDGE_ON = {0xe0, 0xff, 0xdf}, C_INK = {0x0a, 0x30, 0x04},
                 C_PALE = {0xb8, 0xff, 0xb4}, C_YELLOW = {0x5c, 0xe5, 0xff}, C_WHITE = {255, 255, 255}, C_BLACK = {0, 0, 0};
/* what pcmenu.c calls them */
#define C_TEXT         C_WHITE
#define C_MUTED        C_PALE
#define C_ACCENT       C_PALE
#define C_RED          C_YELLOW      /* the dot of "applies at the next start" */
#define C_BORDER       C_EDGE
#define C_PANEL        C_GLASS_LO
#define C_FOOT         C_INK
#define C_ROW_SEL      C_ON1
#define C_TAB_ON       C_YELLOW
#define C_SEL_TEXT     C_WHITE
#define C_SEL_VALUE    C_WHITE
#define C_SEL_KEY2     C_INK
#define C_SEL_MUTED    C_INK
#define C_SEL_LINE     C_EDGE_ON
#define C_SEL_LINE_CAP C_YELLOW
#define C_NOTE         C_YELLOW
static int panel_line(float s) { int t = (int)(2 * s); return t < 1 ? 1 : t; }
static void panel_box(int x, int y, int w, int h, int t, Rgb c) {      /* a border t thick, inside the box */
    rect(x, y, w, t, c, 1); rect(x, y + h - t, w, t, c, 1); rect(x, y + t, t, h - 2 * t, c, 1); rect(x + w - t, y + t, t, h - 2 * t, c, 1);
}
/* the monitor from x0 to the right edge (the launcher's gen:crt at this scale): the bezel's bz pixels, then the glass, green at
 * its middle and darker out to its rim, with grid lines and scan lines */
static void panel_glass(int x0, int W, int H, float s, int bz) {
    int grid = (int)(92 * s), line = (int)(2 * s + 0.5f), scan = (int)(5 * s + 0.5f);
    if (line < 1) line = 1;
    if (scan < 3) scan = 3;
    for (int y = 0; y < H; y++) for (int x = x0; x < W; x++) {
        if (x < x0 + bz) { put(x, y, mix(C_BEZEL0, C_BEZEL1, (float)y / H), 1); continue; }
        float dx = ((x + 0.5f - x0) / (W - x0) - 0.5f) / 0.6f, dy = ((y + 0.5f) / H - 0.4f) / 0.75f, d = sqrtf(dx * dx + dy * dy);
        Rgb g = mix(C_GLASS, C_GLASS_LO, d > 1 ? 1 : d);
        if ((x - x0 + (int)(36 * s)) % grid < line || (y + (int)(58 * s)) % grid < line) g = mix(g, C_GRID, 0.22f);
        put(x, y, mix(C_BLACK, g, y % scan < (scan * 2 + 2) / 5 ? 0.8f : 1), 1);
    }
}
static void panel_ground(int W, int H, float s, float edge) {
    rect(0, 0, (int)edge, H, C_BEZEL1, 1);
    panel_glass((int)edge, W, H, s, (int)(12 * s));
}
static void panel_sel(float left, float y, float width, float rowh, float s, int cap, int row) {
    (void)row;
    int h = (int)(rowh - 4 * s), y0 = (int)(y + 2 * s);
    for (int j = 0; j < h; j++) rect((int)left, y0 + j, (int)width, 1, mix(C_ON0, C_ON1, (float)j / h), 1);
    panel_box((int)left, y0, (int)width, h, panel_line(s), cap ? C_YELLOW : C_EDGE_ON);
}
static void panel_row(float left, float y, float width, float rowh, float s) {
    int h = (int)(rowh - 4 * s), y0 = (int)(y + 2 * s);
    rect((int)left, y0, (int)width, h, C_INK, 0.55f);
    panel_box((int)left, y0, (int)width, h, panel_line(s * 0.6f), C_EDGE);
}
static void panel_foot(int ex, int W, int H, float band_y, float s) {
    int x = ex + (int)(12 * s);
    rect(x, (int)band_y, W - x, (int)(H - 64 * s) - (int)band_y, C_BLACK, 0.45f);
    rect(x, (int)(H - 64 * s), W - x, (int)(64 * s) + 1, C_BLACK, 0.72f);
    rect(x, (int)(H - 64 * s), W - x, panel_line(s), C_WHITE, 0.25f);
}
static void draw_prep(int W, int H) {
    float s = scale_of(W, H);
    alloc_panel(W, H);
    if (!g_px) return;
    g_rect[0] = 0; g_rect[1] = 0; g_rect[2] = W; g_rect[3] = H;
    if (g_bg && (g_bg_w != W || g_bg_h != H)) { free(g_bg); g_bg = NULL; }
    if (!g_bg) {
        panel_glass(0, W, H, s, 0);
        float px = 22 * s, h = 46 * s;
        int w = (int)(text_w(&g_f_head, "First start", px, 0) + h * 1.4f);
        rect((int)(72 * s), (int)(60 * s), w, (int)h, C_ON1, 1);
        panel_box((int)(72 * s), (int)(60 * s), w, (int)h, panel_line(s * 1.5f), C_EDGE_ON);
        text(&g_f_head, 72 * s + h * 0.7f, (int)(60 * s + h * 0.5f + px * 0.36f), "First start", px, C_WHITE, 0);
        text(&g_f_head, 72 * s, (int)(150 * s + 54 * s * 0.78f), "Preparing shaders", 54 * s, C_WHITE, 0);
        text(&g_f_ui, 72 * s, (int)(596 * s), "First start only  \xC2\xB7  Closing the window keeps what is done", 16 * s, C_PALE, 0);
        rect(0, (int)(H - 64 * s), W, (int)(64 * s) + 1, C_BLACK, 0.72f);
        rect(0, (int)(H - 64 * s), W, panel_line(s), C_WHITE, 0.25f);
        text_a(&g_f_ui, 72 * s, (int)(H - 32 * s + 15 * s * 0.36f), g_prep.info, 15 * s, C_WHITE, 0, 0.8f);
        g_bg = malloc((size_t)W * H * 4); g_bg_w = W; g_bg_h = H;
        if (g_bg) memcpy(g_bg, g_px, (size_t)W * H * 4);
    } else memcpy(g_px, g_bg, (size_t)W * H * 4);
    char t[64];
    float big = 84 * s, x = 72 * s;
    int pb = (int)(430 * s + big * 0.78f), pct = g_prep.pct < 0 ? 0 : g_prep.pct > 100 ? 100 : g_prep.pct;
    snprintf(t, sizeof t, "%d", g_prep.pct);
    x = text(&g_f_head, x, pb, t, big, C_WHITE, 0);
    x = text(&g_f_head, x + 2 * s, pb, "%", 36 * s, C_PALE, 0) + 18 * s;
    if (g_prep.reading) snprintf(t, sizeof t, "reading the game data");
    else snprintf(t, sizeof t, "%lld of about %lld stages", g_prep.done, g_prep.total);
    text(&g_f_ui, x, pb - (int)(26 * s), t, 18 * s, C_PALE, 0);
    if (g_prep.eta >= 0) snprintf(t, sizeof t, "about %d:%02d left", g_prep.eta / 60, g_prep.eta % 60);
    else snprintf(t, sizeof t, "working out the time left");
    text(&g_f_ui, x, pb, t, 18 * s, C_PALE, 0);
    int bx = (int)(72 * s), by = (int)(536 * s), bw = (int)(560 * s), bh = (int)(22 * s);
    rect(bx, by, bw, bh, C_INK, 0.55f);
    rect(bx, by, bw * pct / 100, bh, C_ON0, 1);
    panel_box(bx, by, bw, bh, panel_line(s * 1.5f), C_EDGE_ON);
}
