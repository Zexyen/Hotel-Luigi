#ifndef LM3_GAME_FX_H
#define LM3_GAME_FX_H
/* What the renderer knows of Luigi's Mansion 3: Affogato's runtime/nvn_vk_game_fx.h includes this first and fills in the rest. */

/* The fragment stages of the picture's last steps (raw Maxwell code, FNV-1a), issue 96:
 *   FX_TAA_T0 / FX_TAA_T1: AAPostProcess (p00001..p00008), the game's temporal anti-aliasing; the HDR scene is on t0 (p00001/2/4/7)
 *     or t1 (p00003/5/6/8). The upscaler runs on the raw jittered scene right before this draw.
 *   FX_DOF: the depth of field's composite (p01864), blended onto what the TAA wrote (moved onto the upscaled output).
 *   FX_DOWN: the bloom's bright pass (p01867), where the upscaler runs when a scene skips the TAA.
 *   FX_GRAIN: PostProcessEnd (p01971), the tone map with its 3D table, into the window texture. */
#define game_stage_fx game_stage_fx
static int game_stage_fx(uint64_t h) {
    switch (h) {
    case 0x77856bdc5e6a62ecULL: case 0xaede2ef7ffc33eefULL: case 0xc497e5443269d2d4ULL: case 0x2f7954f0a71b34a5ULL: return FX_TAA_T0;
    case 0xb3f75b9bb712c76fULL: case 0x54b593f5f4651b54ULL: case 0xd0231aab61f46aecULL: case 0x8c01dcd3d27415e5ULL: return FX_TAA_T1;
    case 0xcb0ef31595e9ffaaULL: return FX_DOF;
    case 0x22f8e28cfed32686ULL: return FX_DOWN;
    case 0xc1784809a37c5225ULL: return FX_GRAIN;
    }
    return 0;
}

/* While a temporal upscaler runs, the game's own temporal anti-aliasing hands the scene through: blended twice, it smeared. The
 * 3-target variants also keep the depth they write. AG_VK_NOTAA=1: always (the raw scene). */
#define game_stage_patch game_stage_patch
static int fsr_temporal(void);
static int game_stage_patch(int fx) {
    static int raw = -1;
    if (fx != FX_TAA_T0 && fx != FX_TAA_T1) return 0;
    if (raw < 0) { const char *e = getenv("AG_VK_NOTAA"); raw = e && atoi(e) != 0; if (raw) printf("nvn_vk: AG_VK_NOTAA=1: the game's temporal anti-aliasing hands the scene through\n"); }
    return raw || fsr_temporal() ? fx : 0;
}
static void game_stage_patch_text(int patch, char **glsl) {
    char *g = *glsl, *m = strstr(g, "void main()"), body[320], *out;
    if (!m) return;
    const char *tex = patch == FX_TAA_T0 ? "mx_t0_sampler2D" : "mx_t1_sampler2D";
    if (strstr(g, "out vec4 frag2;")) snprintf(body, sizeof body,
        "void main() {\n  vec4 c = vec4(textureLod(%s, in_attr0.xy, 0.0).rgb, 0.0);\n  frag0 = c; frag1 = c;\n  frag2 = vec4(textureLod(mx_t3_sampler2D, in_attr0.xy, 0.0).r, 0.0, 0.0, 0.0);\n}\n", tex);
    else snprintf(body, sizeof body, "void main() {\n  frag0 = vec4(textureLod(%s, in_attr0.xy, 0.0).rgb, 0.0);\n}\n", tex);
    size_t head = (size_t)(m - g);
    if (!(out = malloc(head + strlen(body) + 1))) return;
    memcpy(out, g, head); strcpy(out + head, body);
    free(g);
    *glsl = out;
}

/* HDR (hdr_output), the scene's bright parts above white. The tone map (FX_GRAIN) puts the square root of each channel
 * of the exposed scene, scaled (c3[0..2]) and moved by half a texel (c3[64..66]), through a 3D table that holds the curve and the
 * grading, clamped to the table's edge: whatever is brighter comes out as the edge, white. With e the light of the largest
 * channel over the light at the edge, the grey axis of the table (measured in the lobby, e = 0.31 .. 1.1) is a straight line up to
 * about e = 0.4, y = 0.55, and then f = 1 - 0.45 * ((1 - e) / 0.6)^1.5. The translation made here leaves the game's colour as it
 * is and multiplies it by one gain per pixel, h / f, where h goes on from the same point with the same slope (1.125) but ends at
 * P (peak / white, var in eighths) and not at 1: the gain is 1 up to e = 0.4 and tends to P for the brightest lights. One gain
 * for the three channels keeps the hue the game's table gave the pixel. A stage without the text looked for stays as it is
 * (white at most) and says so. */
#define game_hdr_stage_text game_hdr_stage_text
static void game_hdr_stage_text(char **glsl, uint32_t var) {
    var &= 0xffff;
    char *t = *glsl, *at[3], *m = strstr(t, "\nvoid main() {"), *o, *w, *from;
    int n = 0;
    for (char *f = t; n < 3 && (f = strstr(f, "u]))); f = mx_sat(f);")) != NULL; f++) {
        int k = f - t >= 5 ? atoi(f - 2) : 0;
        if (k >= 64 && k <= 66 && !strncmp(f - 5, "c3[", 3)) at[n++] = f + 7;
    }
    if (n != 3 || !m || !strstr(t, " frag0 = vec4(") || !(o = malloc(strlen(t) + 2000))) {
        printf("nvn_vk_hdr: the tone map stage does not have the text looked for: its picture stays at white or below\n"); fflush(stdout);
        return;
    }
    w = o; from = t;
#define PUT(to) do { memcpy(w, from, (size_t)((to) - from)); w += (to) - from; from = (to); } while (0)
    PUT(m + 1);
    w += sprintf(w, "float mx_hdr_u = 0.0;\nvoid mx_main() {"); from += strlen("void main() {");
    for (int i = 0; i < 3; i++) { PUT(at[i]); w += sprintf(w, "{ float hf = F(c3[%du]); mx_hdr_u = max(mx_hdr_u, (f - hf) / (1.0 - 2.0 * hf)); } ", atoi(at[i] - 9)); }
    PUT(t + strlen(t));
#undef PUT
    sprintf(w, "\nvoid main() {\n  mx_main();\n"
               "  float e = min(mx_hdr_u * mx_hdr_u, 1e6), T = %u.%03u - 0.55;\n"
               "  if (e > 0.4) frag0.rgb *= max((0.55 + T * (1.0 - exp((0.4 - e) * 1.125 / T))) / (1.0 - 0.45 * pow((1.0 - min(e, 1.0)) / 0.6, 1.5)), 1.0);\n"
               "}\n", var / 8, (var & 7) * 125);
    free(t);
    *glsl = o;
}

/* shadow_scale (issue 107): D16 2D, 2D array, cube and cube array maps, square, 128 .. 2048 */
#define game_shadow_map game_shadow_map
static int game_shadow_map(int format, int target, int w, int h, int layers) {
    (void)layers;
    return format == 0x32 && (target == 1 || target == 4 || target == 8 || target == 9) && w == h && w >= 128 && w <= 2048;
}
/* The shadow filters snap to floor(uv * size + 0.5) / size with sizes the game writes to constant buffer 6 (32 lights) and 3. */
#define GAME_SHADOW_TEXEL_CBS (1u << 6 | 1u << 3)
/* The still part of a light's shadow is copied into its moving map every frame, through an R16 view (vertex 0x59763bc5, fragment 0x6632cd6f). */
#define GAME_SHADOW_COPY_VS 0x59763bc5u
#define GAME_SHADOW_COPY_FS 0x6632cd6fu

#define GAME_BLOOM_FORMAT 0x3f                     /* the bloom pyramid is R11G11B10F (issue 236) */
#define GAME_SCENE_FULL_SIZE 1                     /* the scene, its G-buffer included, is 1920x1080 like the window texture (issue 96) */
#define GAME_UPSCALED_DOF 1                        /* the depth of field draws onto the upscaler's picture */
#define GAME_TEX_ALIASES 1                         /* one memory pool for the frame's targets, D16 maps written through R16 views (issue 46) */
#define GAME_FEEDBACK_SYNC 1                       /* light and particle draws read the depth and colour they are drawn over */
#define GAME_BOOT_SHADERS 1                        /* about 5,300 programs before the first frame, no containers */
#define GAME_INT_TEX_AHEAD 1                       /* light grids and packed G-buffers */
/* What it draws with from the title to the lobby: 132 of 200 pipelines with one target in the first pass, 56 of 70 with two in the G-buffer's. */
#define GAME_WARM_PASSES \
    {1, 1, {VK_FORMAT_B10G11R11_UFLOAT_PACK32}, VK_FORMAT_D32_SFLOAT_S8_UINT}, \
    {2, 2, {VK_FORMAT_R32_UINT, VK_FORMAT_R8G8B8A8_UINT}, VK_FORMAT_D32_SFLOAT_S8_UINT}, \
    {2, 2, {VK_FORMAT_B10G11R11_UFLOAT_PACK32, VK_FORMAT_B10G11R11_UFLOAT_PACK32}, VK_FORMAT_D32_SFLOAT_S8_UINT}, \
    {3, 3, {VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_UNORM}, VK_FORMAT_UNDEFINED}, \
    {0, 0, {0}, VK_FORMAT_D16_UNORM}
#define GAME_FINISH_WAIT 0                         /* #128: it finishes the queue every frame and reads what the GPU wrote behind a fence; the wait cost a frame's overlap */
#endif
