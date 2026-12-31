# Progress

Last updated: 2026-12-31. Branch `screensaver-uk-keyboard`, pushed to
`batguitars/teletype`. No pull request opened.

## Status

| Commit | What |
|---|---|
| `50dcfd4` | UK keyboard, screensaver styles and timeout |
| `dd8f22d` | `LIVE.CAL` calibration screen |
| `7dc49eb` | Version text shows the full tag name |

- All 67 tests pass; the simulator and firmware build without errors.
- `dd8f22d` was flashed to a module on 2026-12-30. The flash read back correctly
  and the module starts up showing `DD8F22D`. The user
  tested it on the module and reported that everything works.
- Released as `v5.0.1-uk` on 2026-12-31, see [Release](#release).
- **Only 88 bytes of program flash are free.** Even a small fix may not fit
  without freeing space first.

## New ops

| Op | Values | Default |
|---|---|---|
| `DEVICE.KBD` | 0 US, 1 UK | 0 |
| `DEVICE.SAVER` | 0 blank, 1 drifting text, 2 stars | 0 |
| `DEVICE.SAVER.T` | minutes, 0 = never, max 240 | 10 |
| `LIVE.CAL` | shows calibration, `LIVE.OFF` closes it | |

## Before flashing

`flash.sh` erases scenes, device settings and calibration, and carries on if a
step fails.

1. Back up scenes to USB.
2. Save the calibration if there is any (next section).
3. Flash in bootloader mode: `sh flash.sh` from `module/`. The development
   machine is a VM on a Mac; passing the USB device through to it works.
4. Press the front button at the first-start prompt, restore scenes from USB,
   then run `DEVICE.KBD 1` in live mode.

## CV calibration recovery

**Recovered on 2026-12-30** from the module. The values are in `AJH_calib.tx`, a
local file that must not be committed (listed in `.git/info/exclude`).

USB backups don't include calibration. Options:

1. **Original readings:** enter `CV.CAL n mv1v mv3v` again for each output.
2. **Full flash dump, before erasing**, in bootloader mode:
   - Mac (Homebrew, `dfu-programmer` 0.7 or later):
     `dfu-programmer at32uc3b0512 read > ~/teletype-before-flash.hex`
   - This VM (0.6.1, which has no `read` command):
     `dfu-programmer at32uc3b0512 dump > ~/teletype-before-flash.bin`
   - The Mac command is untested. Check that the file isn't empty or just usage text.
   - The VM command worked on 2026-12-30 (two identical 512 KB reads).
   - Don't use `module/read.sh`: it overwrites `teletype.hex`.
   - The values are in `cal_data_t` inside `nvram_data_t` (`module/flash.h`),
     which starts at `0x8004e000` in this build. Use the layout of the firmware
     that was on the module, as it may differ.
   - For each output, `cv_cal_get_mv()` in `src/scale.c` turns the stored `m` and
     `b` back into the two `CV.CAL` readings. `m = 1, b = 0` is uncalibrated.
     Outputs are in hardware order, reversed if `DEVICE.FLIP` is on.
3. **`LIVE.CAL`:** shows the `CV.CAL` commands to retype. It only helps for updates
   made after this firmware is installed, not for the first flash.
4. **Measure again** with a multimeter, see `CV.CAL` in
   `docs/ops/calibration.toml`.

`IN` and `PARAM` can't be typed back in. Redo them with `IN.CAL.MIN` /
`IN.CAL.MAX` and `PARAM.CAL.MIN` / `PARAM.CAL.MAX`. Fader calibration isn't shown
by `LIVE.CAL`.

## Option: cut the screensaver back to blank only

Not done; the animations are being kept for now. Measured with real builds of
`50dcfd4`, before `LIVE.CAL` was added:

| Option | Flash gained | Code reduction |
|---|---|---|
| A: remove the animations, keep `DEVICE.SAVER` | 1,048 bytes | about 670 bytes |
| B: also remove `DEVICE.SAVER` and its help | 1,160 bytes | about 830 bytes |

Part of the gain comes from how the linker aligns sections, so measure again. RAM
only drops by about 100 bytes.

**A:** in `module/screensaver.c`, remove the text and stars code and leave only the
part of `screensaver_step()` that clears one 8-pixel band per frame. Styles 1 and 2
would still be accepted but show a blank screen, so also update
`SCREENSAVER_STYLE_COUNT`, the tests, the help and the docs.

**B:** do A, then remove `op_DEVICE_SAVER` from `src/ops/hardware.c`,
`src/ops/hardware.h`, `src/ops/op.c` and `src/match_token.rl`, and run
`python3 utils/op_enums.py`. Remove its lines from `module/help_mode.c` (and lower
`HELP2_LENGTH`), the docs and the tests. Keep `DEVICE.SAVER.T`.

Keep the wake fixes in `module/main.c` either way. Another place to look for space
is the 17 pages of help text, which hasn't been measured.

## Decisions

- **Default timeout is 10 minutes**, was 90.
- **Settings typed in live mode are saved to flash.** Scripts only change them
  until power off, so a script can't wear out the flash.
- **UK `shift-3` types `#`:** the font has no pound sign, and some ops need `#`
  (`EX.M.N#`). `shift-` backtick types nothing, as there's no not sign.
- **The UK table is in `src/keyboard_layout.c`**, so it can be tested and the
  `libavr32` submodule stays unchanged.
- **The key that wakes the screen does nothing else**, including F1-F10.
- **Waking only redraws the screen.** Resetting the mode lost unsaved edits.
- **Turning the knob counts as activity**, ignoring small jitter.
- **Each screensaver frame draws at most one 8-pixel line**, because drawing
  pauses interrupts and could affect trigger timing.
- **`LIVE.CAL` is a live screen**, not a set of ops, so everything shows at once.

## Checked on the module (2026-12-30)

- [x] UK keys: `"` `@` `#` `~` `\` `|`, and `alt-\` for grid controls
- [x] Settings survive a power cycle
- [x] Each screensaver style, with `DEVICE.SAVER.T 1`
- [x] A half-typed line is still there after waking
- [x] The knob delays the screensaver and wakes the screen, and noise doesn't
- [x] No trigger timing wobble with a fast clock and the stars on
- [x] `LIVE.CAL` layout, and that its values match what was entered
- [ ] Decide whether to open a pull request, and whether to free up flash

## Release

[`v5.0.1-uk`](https://github.com/batguitars/teletype/releases/tag/v5.0.1-uk),
published on the fork on 2026-12-31 as an unofficial build.

- The tag points to `7be9c71`. The startup screen shows `v5.0.1-uk 7BE9C71`.
- `teletype.zip` SHA-256:
  `f43247c94043fa27cd5bade7399bf097a5f2c9d05cefb648291724cc0afd3c53`
- The zip was replaced once on the same day: the first one showed
  `v5.0.0 7BE9C71`. Only the version text and docs differ.
- **This exact build hasn't been flashed.** Its firmware source is the same as the
  tested `dd8f22d`, apart from the version text.
- The full name was set by hand for this build. A build from the tag itself shows
  `v5.0.1`, as the fix (`7dc49eb`) came after it. Later builds don't need this.

For the next release:

1. Tag the commit before building, so that the version text is right.
2. Build the firmware and docs from clean copies of that commit. The docs need
   `pandoc`, `latexmk`, `xelatex` and `utils/requirements.pip`. Unpacked copies of
   these are in `~/.cache/teletype-release`.
3. Zip `teletype.hex`, `flash.sh`, `update_firmware.command`, `teletype.pdf`,
   `teletype.html`, `cheatsheet.pdf` and `cheatsheet-i2c.pdf`. `make release` looks
   for `cheatsheet.pdf` in the wrong folder and leaves out the I2C one.
4. Warn in the release notes that flashing erases scenes, settings and calibration.

## Building

The AVR32 toolchain is in `~/avr32-tools`. It's x86-only, so it runs through QEMU
wrappers on this arm64 machine. `ragel` is in `~/avr32-tools/host/bin`.

```bash
export PATH=~/avr32-tools/bin:~/avr32-tools/host/bin:$PATH
cd module && make -j2
```

- Run the tests and simulator builds in a separate copy of the repo. They share
  `src/*.o` with each other, compiled for a different CPU to the firmware's.
- Free flash is `0x4e000` minus the size of `module/teletype.bin`.
- Format with `clang-format` 18. Version 23 ignores this repo's style
  for `.c` files.
- The version text is the latest tag plus the commit, so the tags must be fetched.
