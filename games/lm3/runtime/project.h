/* Hotel Luigi's identity and settings: what the shared runtime, launcher and build tool (affogato/) know of this game. The
 * names are read by C, C++, resources, CMake and agbuild's build.rs, which takes the lines `#define PROJECT_X "..."` as they
 * are. affogato/runtime/game_options.h explains every GAME_* setting and has its default. */
#ifndef PROJECT_H
#define PROJECT_H
#define PROJECT_NAME "Hotel Luigi"       /* as the player sees it: window titles, messages, shortcuts */
#define PROJECT_SLUG "hotel-luigi"       /* window and desktop ids */
#define PROJECT_LAUNCHER "hotel-luigi-game"      /* the programs' names since the first release: the players' shortcuts start them */
#define PROJECT_PROGRAM "hotel-luigi-runtime"
#define PROJECT_ENV "HL"                 /* the players' variables: HL_X is read as AG_X */
#define PROJECT_REPO "Zexyen/Hotel-Luigi"        /* the launcher updates from its releases */
#define PROJECT_APPIMAGE_DIR "hotel-luigi"       /* the AppImage's folder in ~/.local/share, since v0.2 */

#define LAUNCHER_FONTS {"MPLUSRounded1c-ExtraBold.ttf", "M PLUS Rounded 1c", 800}, {"RussoOne-Regular.ttf", "Russo One", 400}      /* launcher/ui/fonts */

/* The 13 codes main 1.4.0 checks (0x7100081970..0x7100081adc). */
#define GAME_LANGUAGES(X) \
    X("en-US", "English (US)") X("en-GB", "English (UK)") X("es", "Spanish (Spain)") X("es-419", "Spanish (LatAm)") X("fr", "French") \
    X("fr-CA", "French (Canada)") X("de", "German") X("it", "Italian") X("nl", "Dutch") X("ja", "Japanese") X("ko", "Korean") \
    X("zh-Hans", "Chinese (Simp.)") X("zh-Hant", "Chinese (Trad.)")

#define GAME_IMPORTS register_lm3_imports        /* lm3_imports.c: imports of nnSdk 7.3.2 this game alone uses */
#define GAME_IMAGE_OPTIONS lm3_image_options     /* lm3_imports.c: frame_rate and aspect_ratio constants of main */
#define GAME_NNSDK 732                           /* nn::nvn's structs as main 1.4.0 has them */

#define GAME_FPS 30                      /* the console's; above it lm3_image_options and the hooks step by real time */
#define GAME_HAS_CUTSCENE_FPS 0
#define GAME_DECK_HANDHELD 1
#define GAME_FLASHLOG 0
#define GAME_SWITCHES(X) \
    X(HUD, "hud", "HUD", "Off hides health, money and the map in the story", \
      "Off: no health, money or map on screen in the story, for a clean picture. Menus, button prompts and talk stay.") \
    X(MUSIC, "music", "Music", "Off mutes the music and keeps sound effects and voices", \
      "Off: no background music in menus and play. Sound effects and voices stay, and cutscenes keep their own music.") \
    X(SS_TIMER, "scarescraper_timer", "ScareScraper timer", "Off stops the floor clock in ScareScraper", \
      "Off: the floor clock in ScareScraper stands still, for a run without time pressure. A floor still ends when its goal is met. In a room with other PCs, the host's setting is the room's.") \
    X(SS_TRAPS, "scarescraper_traps", "ScareScraper traps", "Off lets a solo player go from traps at once", \
      "Off: with one player on this PC, a ScareScraper trap lets you go at once. Two or more players on this PC, or another PC in the room, keep the traps.")

#define GAME_NATIVE_H_DOCKED 1080
#define GAME_NATIVE_H_HANDHELD 720
#define GAME_HAS_ASPECT 2                /* drawn into the 16:9 window texture (game_shim_eh.c h_aspect), shown wider or narrower */
#define GAME_HAS_SHADOW_SCALE 1
#define GAME_HAS_SURROUND 1
#define GAME_HAS_XBOX_COLOURED 1
#define GAME_PROMPT_TEXTURES 1           /* prompts.c paints the font pages and button pictures in their own memory */
#define GAME_PAD_BIND_IN_PLAY 1          /* the menus keep their own buttons */
#define GAME_HAS_SWAP_CONFIRM 0          /* the Face buttons row does it: the game's menus and prompts follow */

#define GAME_GFX_PRESETS(X) \
    X("resolution_scale", "0.5", "1.0", "1.6", "2.0") \
    X("shadow_scale",     "1",   "1",   "2",   "4") \
    X("hud_upscale",      "off", "off", "2x",  "4x") \
    X("deband",           "off", "on",  "on",  "on")

/* what the buttons do in play, in the panel's Keyboard & Mouse and Controller Buttons pages */
#define GAME_ROW_TEXTS(X) \
    X("kb_l", "Suction Shot (Alt)", "") X("kb_zl", "Poltergust Blow", "") X("kb_zr", "Poltergust Suction", "") X("kb_r", "Strobulb (Alt)", "") \
    X("kb_r3", "Gooigi", "") X("kb_a", "Strobulb / Interact", "") X("kb_b", "Cancel / Back", "") X("kb_x", "Dark-Light Device", "") \
    X("kb_y", "Suction Shot", "") X("kb_plus", "Pause", "") X("kb_minus", "Virtual Boo", "") X("pad_l", "Suction Shot (Alt)", "") \
    X("pad_zl", "Poltergust Blow", "") X("pad_zr", "Poltergust Suction", "") X("pad_r", "Strobulb (Alt)", "") X("pad_r3", "Gooigi", "") \
    X("pad_a", "Strobulb / Interact", "") X("pad_b", "Cancel / Back", "") X("pad_x", "Dark-Light Device", "") X("pad_y", "Suction Shot", "") \
    X("pad_plus", "Pause", "") X("pad_minus", "Virtual Boo", "") X("kb_ls_up", "Move Up", "") X("kb_ls_down", "Move Down", "") \
    X("kb_ls_left", "Move Left", "") X("kb_ls_right", "Move Right", "") X("kb_rs_up", "Camera Up", "") X("kb_rs_down", "Camera Down", "") \
    X("kb_rs_left", "Camera Left", "") X("kb_rs_right", "Camera Right", "") \
    X("multiplayer", "Multiplayer", "ScareScraper with other PCs, through its Local Wireless: over Steam (it must be running) or on this network") \
    X("pad_controls", "", "Gives every button of gameplay another controller button. The menus keep their own buttons, and the game's prompts follow yours.")

/* The ScareScraper over Steam or a LAN. The names are those of the released versions, which must find each other. */
#define GAME_MULTIPLAYER 1
#define GAME_MP_DEFAULT "steam"
#define GAME_MP_KEYS "hl_"
#define GAME_MP_ID "lm3_140"
#define GAME_MP_MAGIC "HLMP"
#define GAME_MP_CODE_PREFIX "HL-"
#define GAME_MP_LAN_PORT 39876
#define GAME_MP_WHERE "ScareScraper > Local Wireless"
#endif
