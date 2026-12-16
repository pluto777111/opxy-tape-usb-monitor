# OP–XY USB Monitor and Tape send

Play USB-C backing audio alongside the OP–XY's 3.5 mm input. **USB Monitor** adds a dry feed after the project mixer. **USB Tape** feeds the same input into the Tape buffer for slicing and punch-ins. Either route can run independently, and both can run while the 3.5 mm input feeds External Audio.

## Build the standalone package

You need Git, Python 3.11 or newer, and your own stock OP–XY OS **1.2.1** `os.ldr`. Clone this package and the pinned Open-XY **0.0.8** SDK into sibling directories. Store your stock image and build output outside the checkouts.

```sh
git clone https://github.com/pluto777111/opxy-tape-usb-monitor.git
git clone https://github.com/etcetc000/open-xy.git
cd open-xy
git switch --detach 234a769bc985f2af1344799e4b6874141d20b373
git apply ../opxy-tape-usb-monitor/patch/open-xy-0.0.8-usb-monitor.patch
python3 sdk.py toolchain fetch
```

On Apple silicon, extract `lib/gcc/bfin-elf/8.0.0/libgcc.a` from the pinned Windows toolchain archive and copy that one file to the same relative path under `open-xy/local/toolchain/`. The patch verifies the archive member against Open-XY's Windows profile before using it for Blackfin arithmetic. The Windows toolchain already has this file. [Pinned Open-XY Windows toolchain archive](https://github.com/etcetc000/open-xy/releases/download/toolchain-1/open-xy-toolchain-windows-x86_64.zip)

```sh
python3 sdk.py build --extension ../opxy-tape-usb-monitor/extension --stock-os /path/to/stock/os.ldr --profiling off --out /path/to/new-build
```

Use the Open-XY guide to install the entire generated `candidate/` folder and keep a copy of the stock image for recovery. The native build reproduced the firmware byte for byte from a fresh source compilation on Apple silicon. Device testing of this standalone package and Windows validation are pending. [Open-XY build and installation guide](https://github.com/etcetc000/open-xy/blob/234a769bc985f2af1344799e4b6874141d20b373/docs/build.md)

## Standalone controls

On **Aux 5 → M1**, select and enable **Audio Input** for the 3.5 mm jack. Hold **Shift** to show the USB controls and press **M1** while holding Shift to switch pages.

| Page | Encoder | Control | Default |
| --- | --- | --- | --- |
| First | 2 | USB Monitor | Off |
| First | 3 | USB Level | −12 dB |
| First | 4 | USB Tape | Off |
| Second | 1 | Tape Level | 0 dB |

USB Monitor and USB Tape each offer Off, Stereo, Left, and Right. Both level controls offer −24, −18, −12, −6, and 0 dB. Enable both USB routes to hear the dry backing while punching into the Tape buffer. The dry monitor joins after the project mixer, so project mixer settings do not set its level. Audibility through a project switch still needs a standalone device test. The standalone package uses stock analog input processing. Auto-Tune and the analog channel selectors are part of the integrated build described below.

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

The SDK patch includes Open-XY code under the [Open-XY MIT license](LICENSE-OPEN-XY).
