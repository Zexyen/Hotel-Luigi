/* Luigi's Mansion 3 for the ray tracing: Affogato's runtime/nvn_vk_rt.c includes this through nvn_vk_game_rt.h, which says what each
 * part is for. The camera comes from game_shim_eh.c's camera hook (game_cam_ring). */
#define GAME_RT_GBUF_SAMPLER_TYPE "usampler2D"
/* the pre-pass's R32UI: a packed view-space normal in bits 22..31 and 8..21, the pixel's roughness in the low byte (the
 * game's light stages read both there) */
#define GAME_RT_DECODE_NORMAL_GLSL \
    "uint gv = textureLod(gb, uv, 0.0).r; vec2 en = vec2(float(gv >> 22) * (2.0 / 1023.0), float((gv >> 8) & 0x3fffu) * (2.0 / 16383.0)) - 1.0;" \
    " float ef = clamp(1.0 - dot(en, en), 0.0, 1.0); return normalize(vec3(2.0 * en * sqrt(ef), 2.0 * ef - 1.0));"
#define GAME_RT_ROUGHNESS_GLSL "float(textureLod(gb, uv, 0.0).r & 0xffu) / 255.0"
#define GAME_RT_VS_UV_ATTR 9
#define GAME_RT_PROBE_ATTR 12
#define GAME_RT_Z_UP 1

static int rt_mat_add_tex(Tex *t);
static int rt_recover_model_ubo0(const float *cm, int32_t mq[12]);
static float rt_shadow_near_d(Tex *sm);

/* the texture of a fragment stage's sampler i, or NULL */
static Tex *lm3_rt_tex(VStage *fs, int i) {
    Tex *t = NULL; View view; SamplerParams sp;
    unsigned u = fs->smp[i].unit;
    return u < 32 && (nvn_front_handle(R.tpool, R.spool, R.nvn_tex[1][u], &t, &view, &sp) & 1) && t && !t->dead ? t : NULL;
}
/* 1 a draw of the pre-pass (depth + R32UI + RGBA8UI, a fragment stage); 2 a shadow map's draw (D16 alone) while the shadows are on */
static int game_rt_draw_kind(VStage *fs, int mode) {
    if (R.ncol == 2) return fs && R.col[0].tex && R.col[0].tex->b.format == 0xb && R.depth.tex->b.width >= 640;
    return !R.ncol && R.depth.tex->b.format == 0x32 && (mode & 18) && R.ubo[0][0].addr && R.ubo[0][0].size >= 64 ? 2 : 0;
}
static Tex *game_rt_gbuf_tex(void) { return R.col[0].tex; }
static int game_rt_static_model(const float *cm, int32_t mq[12]) { return rt_recover_model_ubo0(cm, mq); }      /* c3[0..15] is transpose(View * Model) */
static int game_rt_is_shadow_map(Tex *depth) { return depth->b.format == 0x32; }
/* the still part of a light's shadow, drawn once and copied every frame (the copies twin_fast_copy leaves to a draw) */
static int game_rt_is_shadow_copy(VStage *fs, Tex *col0, Tex **out_src) {
    if (col0->b.format != 0x32) return 0;
    for (int i = 0; i < fs->nsmp; i++) {
        Tex *t = lm3_rt_tex(fs, i);
        if (t && t != col0 && t->b.format == 0x32 && rt_light_of(t, 0)) { *out_src = t; return 1; }
    }
    return 0;
}
static Tex *game_rt_shadow_map_tex(VStage *fs) {      /* the first */
    for (int i = 0; i < fs->nsmp; i++) {
        Tex *t = fs->smp[i].shadow ? lm3_rt_tex(fs, i) : NULL;
        if (t && t->b.format == 0x32) return t;
    }
    return NULL;
}
/* the occlusion pass: R8 at half the scene's size, reading the pre-pass's R32UI */
static Tex *game_rt_find_ao_target(VStage *fs, Tex *col0, Tex *depth) {
    if (col0->b.format != 0x1 || col0->b.width * 2 != depth->b.width) return NULL;
    for (int i = 0; i < fs->nsmp; i++) {
        Tex *t = lm3_rt_tex(fs, i);
        if (t && t->b.format == 0xb && t->b.width == depth->b.width) return col0;
    }
    return NULL;
}
static int game_rt_is_light_target(Tex *col0) { return col0->b.format == 0x3f; }      /* R11G11B10F */
/* a light by the size of its constants: 176 or 192 bytes a point, 192 with a 1-high texture at unit 3 a colour ramp along a
 * direction, the others a spot, which may project a texture (unit 3) by a matrix */
static int game_rt_parse_light(VStage *fs, float *l) {
    const Range *u = &R.ubo[1][0];
    if (!(fs->cbufs >> 3 & 1) || !u->addr) return 0;
    const float *q = (const float *)P(u->addr);
    Tex *t3 = NULL;
    for (int i = 0; i < fs->nsmp; i++) {
        Tex *t = fs->smp[i].unit == 3 && fs->smp[i].dim == DIM_2D ? lm3_rt_tex(fs, i) : NULL;
        if (t && !(fs->smp[i].shadow && t->b.format == 0x32)) t3 = t;
    }
    if (u->size == 192 && R.ncol == 1 && t3 && t3->b.height == 1) {
        memcpy(l, &q[4], 12); l[3] = q[15]; memcpy(&l[4], &q[8], 12); l[7] = q[14]; memcpy(&l[8], &q[16], 12); l[16] = q[12]; l[17] = q[13];
        int sl = rt_mat_add_tex(t3);               /* its ramp; without a slot left it is a plain point */
        if (sl) { l[13] = 2.0f; l[18] = (float)sl; l[19] = q[3]; }
    } else if (u->size == 176 || u->size == 192) {
        memcpy(l, &q[4], 12); l[3] = q[11]; l[7] = q[10]; memcpy(&l[8], &q[12], 12); l[16] = q[8]; l[17] = q[9];
    } else if (u->size == 208 || u->size == 224 || u->size == 272 || u->size == 304 || u->size == 336) {
        memcpy(l, &q[4], 12); l[3] = q[15]; memcpy(&l[4], &q[8], 12); l[7] = q[14]; memcpy(&l[8], &q[20], 12); l[11] = q[18]; l[12] = q[17]; l[13] = 1.0f; l[14] = q[16];
        l[16] = q[12]; l[17] = q[13];
        int mo = R.ncol == 2 ? 32 : 28;
        if (t3 && t3->b.height > 1 && u->size >= (unsigned)(mo + 16) * 4) {      /* the texture it projects (a pattern: any format) */
            int sl = rt_mat_add_tex(t3);
            if (sl) { l[18] = (float)sl; l[19] = q[19]; memcpy(&l[24], &q[mo], 64); }
        }
    } else return 0;
    if (l[3] > 0.0f && l[3] < 1e4f) l[15] = rt_shadow_near_d(game_rt_shadow_map_tex(fs));      /* below 0: it casts no shadow */
    return 1;
}
static int game_rt_is_material_draw(VStage *fs, Tex *col0) { (void)fs; return R.ncol == 1 && col0->b.format == 0x3f; }
static int game_rt_material_bake_kind(VStage *fs) {
    if (fs->in_attr >> 12 & 1) return 2;
    for (int i = 0; i < fs->nsmp; i++) {           /* a lightmap: BC6H (0x40), 2048 x 2048 */
        Tex *t = fs->smp[i].unit < 31 && !fs->smp[i].shadow && fs->smp[i].dim == DIM_2D ? lm3_rt_tex(fs, i) : NULL;
        if (t && t->b.format == 0x40 && t->b.width >= 1024) return 0x40 + fs->smp[i].unit;
    }
    return 0;
}
static Tex *game_rt_material_albedo(VStage *fs) {      /* unit 3, when it is a colour: an sRGB format (a normal map or a mask there is another kind of material) */
    for (int i = 0; i < fs->nsmp; i++) {
        Tex *t = fs->smp[i].unit == 3 && !fs->smp[i].shadow && fs->smp[i].dim == DIM_2D ? lm3_rt_tex(fs, i) : NULL;
        int f = t ? t->b.format : 0;
        if (f == 0x37 || f == 0x38 || (f >= 0x45 && f <= 0x48) || f == 0x4e || (f >= 0x87 && f <= 0x94) || f == 0x9b || f == 0x9c) return t;
    }
    return NULL;
}
static int game_rt_is_gi_target(Tex *lt, Tex *depth) { return lt && depth && lt->b.width == depth->b.width && game_rt_is_light_target(lt); }
static int game_rt_is_refl_target(Tex *st, Tex *lt) {
    return st && lt && st != lt && st->b.width == lt->b.width && st->b.height == lt->b.height && game_rt_is_light_target(st);
}
