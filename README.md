# OP–XY USB Monitor, Tape Send and Auto-Tune

Play USB-C backing audio alongside the OP–XY's 3.5 mm input. **USB Monitor** adds a dry feed after the project mixer. **USB Tape** feeds the same input into the Tape buffer for slicing and punch-ins. Either USB route can run independently while the 3.5 mm input feeds External Audio. Enable **Auto-Tune** to process a monophonic vocal from either side of the 3.5 mm jack. The package includes the pitch processor, its controls, and the dry analog feed.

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

On **Aux 5 → M1**, choose and enable **Audio Input** for the 3.5 mm jack. Double-press **M2** to open the routing page. Press **M2** again to advance through the settings and back out.

| M2 page | Encoder 1 | Encoder 2 | Encoder 3 | Encoder 4 |
| --- | --- | --- | --- | --- |
| 1 · Routing | Auto-Tune | Analog In | USB Monitor | USB Tape |
| 2 · Levels | USB Level | Tape Level | Line Dry | Strength |
| 3 · Gate | Gate | Range | Hold | Release |
| 4 · Timing | Gate attack | Gate key | Voice hold | Note Hold |
| 5 · Compressor | Threshold | Ratio | Speed | Makeup |

- **Auto-Tune** starts off. **Analog In** starts at Stereo. Left and Right select one side and center it, even with Auto-Tune off. Auto-Tune uses the left channel when Analog In is set to Stereo.
- **USB Monitor** and **USB Tape** each offer Off, Stereo, Left and Right. Both start off. The monitor level starts at −12 dB and Tape Level starts at 0 dB. Both offer −24, −18, −12, −6 and 0 dB.
- **Line Dry** can add one analog channel straight to the mix after Tape and master processing. Leave it Off if you want only the selected External Audio input.
- On **M1**, hold or tap **Shift** for Root, Scale and Drive. Tap Shift again for Octave, Out Level and Mode. Click encoder 3 for Low Cut or Full Bass. Encoder 4 is the total analog bypass. Use the **Auto-Tune** row to toggle pitch processing while keeping your Analog In channel selection.
- On the **Tape** track, use the stock Tape keys to cut up the USB signal whenever USB Tape is on. Leave USB Monitor on for the uninterrupted dry backing alongside the cuts. Analog input continues to use the stock External Audio mixer and sends.
- The dry USB level comes from the USB Level control across project changes. The host tests cover the USB routes surviving a project reset. Playback continuity during a real project switch still needs an OP–XY test.

For a stereo breakout cable, an example is **Analog In Right**, **Auto-Tune On**, **USB Monitor Left**, and **USB Tape Stereo**. The right analog side feeds the tuner, USB left plays dry, and the stereo USB input goes into the Tape buffer.

## Host checks

After applying the patch, run `python3 sdk.py test --extension ../opxy-tape-usb-monitor/extension` from Open-XY. The tests exercise both analog channels, correction and bypass, presets, the gate and compressor, and the air stage. The SDK's `test_extension_runtime.py` fixture covers the controls, project reset, and independent USB monitor, Tape and Line Dry routes.

The SDK patch includes Open-XY code under the [Open-XY MIT license](LICENSE-OPEN-XY).
