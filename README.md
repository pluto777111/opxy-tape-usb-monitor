# OP–XY USB Monitor and Tape send

Play USB-C backing audio alongside the OP–XY's 3.5 mm input. **USB Monitor** adds a dry feed after the project mixer. **USB Tape** feeds the same input into the Tape buffer for slicing and punch-ins. Either route can run independently, and both can run while the 3.5 mm input feeds External Audio.

## Controls in the integrated build

Enable **Audio Input** on Aux 5 → M1 for the 3.5 mm input. Double-press **M2** to open the detail pages and press M2 to advance.

| Detail page | Encoder | Control | Choices and default |
| --- | --- | --- | --- |
| 2 | 4 | Tune in | Left or Right. Default Left. This selects the analog channel for pitch correction. |
| 4 | 3 | USB Monitor | Off, Stereo, Left, Right. Default Off. |
| 4 | 4 | Line Dry | Off, Left, Right. Default Off. This adds a dry analog channel alongside the tuned channel. |
| 5 | 1 | USB Level | −24, −18, −12, −6, or 0 dB. Default −12 dB. |
| 5 | 2 | USB Tape | Off, Stereo, Left, Right. Default Off. |
| 5 | 3 | Tape Level | −24, −18, −12, −6, or 0 dB. Default 0 dB. This sets the Tape send level. |

For backing tracks and vocals, select Audio Input, enable USB Monitor, and play audio from the host into the OP–XY over USB-C. To cut up the backing while the dry feed keeps playing, also enable USB Tape and trigger the usual Tape keys. For Tape-only playback, turn USB Monitor off. Turn it off when using Aux 5's stock USB Audio input if you want to avoid hearing both routes. [fx+tape keyboard controls](https://github.com/pluto777111/open-xy-fx-tape)

A standard stereo USB recording includes the dry monitor. Custom USB routing and multichannel recording continue to use their assigned sources. Because the dry feed joins after the project mixer, it uses its own level control during project changes.

## Build status

These controls describe the integrated Open-XY **0.0.8** build for OP–XY OS **1.2.1**. The device copy of the December 15, 2026 Voice Pool revision with the USB Monitor queue fix was verified by readback. The fix passed a local rebuild and host tests for direct and queued output. Simultaneous monitoring and Tape capture, and the dry feed through project changes, still need hardware verification on that revision.

This repository currently contains documentation for the integrated implementation. Standalone source, an installer, and independent build verification are pending.
