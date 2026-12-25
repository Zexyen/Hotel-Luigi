/* Luigi's Mansion 3's 2D draws at shapes other than 16:9: Affogato's nvn_vk_draw.c includes this before it replays commands and
 * calls the four game_2d_* functions. It sees that file's state (R, stage_fnv, rs_*).
 *
 * The Virtual Boo's menu is 3D and draws itself in the middle 16:9 (a 3D matrix of the UI's vertex stage, into its own RGBA16F
 * image), but its red shadow texts are flat HUD draws, which fill the screen's width: they landed beside their buttons. In a frame
 * with that 3D menu, the flat ones go to the middle too.
 * shortcut: any 3D UI drawn into an RGBA16F image counts as the Virtual Boo; tell them apart if another screen moves.
 * Narrower than 16:9 (16:10, a 1920x1200 laptop screen): the 3D menu is drawn for that shape into the 16:9 window texture, so it
 * spreads past the middle 16:9 (x 1.11), and the flat texts stayed 16:9 beside it ("MapMap" in the pause menu). And the 3D menu
 * itself was cut off at the left and right edges. So narrower than 16:9 the menu is drawn in the middle 16:9 band, as it is wider
 * than 16:9: its 3D draws rs_pic_xstretch x as large (the full width, 0.9 x the height at 16:10; the paused scene shows above and
 * below, as it shows at the sides at 21:9), and the flat texts with it (game_2d_viewport: the same height; their width already is
 * the band's). A smaller viewport for the 3D draws would not do: the menu reaches past the clip volume and is cut there. */
#define UI_VS_FNV 0x0cb739e1u      /* the vertex stage of the game's UI and HUD quads */
static int g_hud_mid_draw;         /* this draw is a flat text of the Virtual Boo's */
static int g_vboo_on;              /* game_2d_begin put a copy of the constants in R.ubo[0][0] */
static Range g_vboo_keep;
static void game_2d_begin(const Cmd *cmd, int indexed) {
    static long long vboo_frame = -1;
    static uint8_t copy[64][4096]; static unsigned ncopy;
    (void)cmd; (void)indexed;
    float p = rs_pic_xstretch();
    int m = 0;
    Range *u = &R.ubo[0][0];
    if (p != 1.0f && R.prog[0] && R.ncol > 0 && R.col[0].tex && u->addr && u->size >= 0x40 && stage_fnv(&R.prog[0]->st[0]) == UI_VS_FNV) {
        const float *c = (const float *)P(u->addr);
        int offscreen = R.col[0].tex->b.format == 0x3f;
        int persp = c[3] != 0.0f || c[7] != 0.0f || c[11] != 0.0f || c[15] != 1.0f;      /* the matrix's w row (column-major) is not (0 0 0 1): 3D; c[11] is -1 only for the parts not turned (the Current Objective box is) */
        if (!persp) m = !offscreen && vboo_frame == nvn_front_frame_next();
        else if (offscreen) {
            vboo_frame = nvn_front_frame_next();
            if (p < 1.0f && u->size <= sizeof copy[0]) {      /* clip x from c[0] c[4] c[8] c[12], y from c[1] c[5] c[9] c[13] */
                uint8_t *dst = copy[ncopy++ & 63];
                float *f = (float *)dst;
                memcpy(dst, c, (size_t)u->size);
                for (int i = 0; i < 4; i++) { f[i * 4] *= p; f[i * 4 + 1] *= p; }
                ring_inval_range((uint64_t)(uintptr_t)dst, u->size);
                g_vboo_keep = *u; g_vboo_on = 1;
                u->addr = (uint64_t)(uintptr_t)dst;
            }
        }
    }
    if (m != g_hud_mid_draw) { g_hud_mid_draw = m; R.dyn_dirty = 1; }
}
static void game_2d_end(void) { if (g_vboo_on) { R.ubo[0][0] = g_vboo_keep; g_vboo_on = 0; } }
static void game_2d_indirect(void) { if (g_hud_mid_draw) { g_hud_mid_draw = 0; R.dyn_dirty = 1; } }
static void game_2d_viewport(float *x, float *y, float *w, float *h) {
    if (!g_hud_mid_draw) return;
    float p = rs_pic_xstretch(), kx = p > 1.0f ? 1.0f / p : 1.0f, ky = p < 1.0f ? p : 1.0f;      /* wider: narrower; narrower: lower, as the 3D menu */
    *x -= *w * (kx - 1.0f) * 0.5f; *w *= kx;
    *y -= *h * (ky - 1.0f) * 0.5f; *h *= ky;
}
