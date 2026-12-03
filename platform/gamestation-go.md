# Witchaven on the Atari GameStation Go

Build: `platform/gamestation-go-build.sh` (needs `SYSROOT`; output in
`output/gamestation-go-armv7hf/`). The shipped binary is built with the GCC 6.3
cross toolchain (`PATH` and `LD_LIBRARY_PATH` pointing at
`eduke32/obj/gamestation-go-tools/gcc6`, `TARGET_LDFLAGS=-fno-use-linker-plugin`).
Run with `run-whaven.sh`.

## Controllers

* The console's built-in controller (`agpio-keys`) and the paired wireless
  gamepad ("LiteStar PC-GamePad") are both mapped through
  `gamecontrollerdb.txt`.
* Every mapped game controller SDL reports is now opened (up to four) and their
  buttons/axes are merged. Previously only the first one was opened, which on
  the console is the built-in controller, so the external pad was never read.
  Controllers that appear later (`SDL_CONTROLLERDEVICEADDED`) are opened too and
  removed ones are closed.
* The pad's trackball is still read directly from evdev (passive, no grab).
* The pad's `LiteStar` evdev node is also watched passively by the keypad reader,
  so its number keys (KP1-KP0, `*`, `#`) inject the same 1-9/0 keys as the
  built-in keypad (weapon selection). Its buttons are not treated as the
  console's front-panel keys (Home/BTN_TR/BTN_MODE/Settings).
* Home: the console's raw joystick button 25 and the mapped `misc1` button act as
  Home. On the LiteStar pad, raw button 25 is its keypad "1" and is ignored as
  Home (the number key comes from its evdev node instead); the pad's own Home is
  `misc1` (b29 / `KEY_HOME`) and works like the console's Home (opens the menu
  in play, quits from a menu).

## Volume buttons

The volume buttons (evdev `KEY_VOLUMEDOWN` 114 / `KEY_VOLUMEUP` 115, SDL
`VOLUMEUP`/`VOLUMEDOWN` scancodes and keycodes) are never delivered to the game:
the direct evdev reader drops them, and the SDL key handler discards them. The
existing short phantom filter (the OS remaps volume to controller A / D-pad down
/ the Down arrow while it also emits the real key on `zadc-keys`) is unchanged.

Set `WHAVEN_GSG_INPUT_DEBUG=1` (or create `gsg-debug` next to the launcher) to log
the controllers opened and raw evdev events to `gsg-input.log`.
