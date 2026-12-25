/* Hotel Luigi's default keyboard and mouse layout: controllers.ini as every version wrote it (nnpad_sdl.c default_ini).
 * X = left mouse, A = right mouse or Enter, B = Space or Backspace, Y = E, ZL = Q or mouse 4, L = R, ZR = Shift, R = F,
 * STICK_R = middle mouse or V, STICK_L = C, D-pad = the arrows or 1 2 3 T, Minus = Tab, Plus = Esc,
 * left stick = W A S D (walk: left Ctrl), right stick = I J K L and the mouse */
#define GAME_KB_KEYS { \
    KB2(VK_RBUTTON, VK_RETURN), KB2(VK_SPACE, VK_BACK), VK_LBUTTON, 'E', 'C', KB2(VK_MBUTTON, 'V'), \
    'R', 'F', KB2('Q', VK_XBUTTON1), VK_SHIFT, VK_ESCAPE, VK_TAB, KB2(VK_LEFT, '1'), KB2(VK_UP, '2'), KB2(VK_RIGHT, '3'), KB2(VK_DOWN, 'T'), \
    'A', 'W', 'D', 'S', 'J', 'I', 'L', 'K', VK_LCONTROL \
}
/* its text, up to the mouse_camera line */
#define GAME_KB_TEXT \
"; Two keys for one button: separated by a comma (A = MOUSE2, ENTER). Pad and keyboard work at the same time (no switch needed).\r\n" \
"; The Pro Controller buttons and what they do in Luigi's Mansion 3:\r\n" \
"; Dark-Light Device (hold)\r\n" \
"X = MOUSE1\r\n" \
"; Strobulb / interact / Slam; confirm in menus\r\n" \
"A = MOUSE2, ENTER\r\n" \
"; back in menus\r\n" \
"B = SPACE, BACKSPACE\r\n" \
"; Suction Shot (plunger)\r\n" \
"Y = E\r\n" \
"; Poltergust suction (hold); ZL + ZR = Burst\r\n" \
"ZR = SHIFT\r\n" \
"; Poltergust blow (hold); ZL + ZR = Burst\r\n" \
"ZL = Q, MOUSE4\r\n" \
"; Suction Shot (alternate); L + R = Dark-Light\r\n" \
"L = R\r\n" \
"; Strobulb (alternate); L + R = Dark-Light\r\n" \
"R = F\r\n" \
"; Gooigi\r\n" \
"STICK_R = MOUSE3, V\r\n" \
"; left stick press\r\n" \
"STICK_L = C\r\n" \
"; pause (also lets the mouse go)\r\n" \
"PLUS = ESC\r\n" \
"; Virtual Boo\r\n" \
"MINUS = TAB\r\n" \
"; D-pad: moves in menus\r\n" \
"LEFT = LEFT, 1\r\nUP = UP, 2\r\nRIGHT = RIGHT, 3\r\nDOWN = DOWN, T\r\n" \
"; Left stick (moving; the menus too). A diagonal is as long as a straight push; WALK held = 0.4 of the travel (walking).\r\n" \
"LSTICK_LEFT = A\r\nLSTICK_UP = W\r\nLSTICK_RIGHT = D\r\nLSTICK_DOWN = S\r\nWALK = LCTRL\r\n" \
"; Right stick (the camera) from keys; the mouse moves it too\r\n" \
"RSTICK_LEFT = J\r\nRSTICK_UP = I\r\nRSTICK_RIGHT = L\r\nRSTICK_DOWN = K\r\n" \
"; The mouse moves the camera (the right stick) once you click into the game (borderless / fullscreen: at once): the cursor\r\n" \
"; is hidden and kept in the window (the capturing click is not passed to the game); Esc (pause) or Alt+Tab lets it go.\r\n" \
"; mouse_sensitivity: 1.0 = full stick at 1200 counts a second (a brisk move); mouse_invert_y = on: mouse up = camera down.\r\n"
