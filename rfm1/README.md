# Windsynth as `.rfm1` (native firmware for FM-1Ception / RemoteFM1)

An adapter over the `plat` family of [FM1VST](https://github.com/Quixotic7/FM1VST)
(commit `e50e77ec`); the firmware itself is untouched. Needs Emscripten 6.0.13.

From the root of this repository, with `FM1VST` and `EMSDK_DIR` pointing to your copies:

```bash
ln -s "$PWD/rfm1" "$FM1VST/core-glue/windsynth"
source "$EMSDK_DIR/emsdk_env.sh"
cd "$FM1VST"
cmake -S . -B build-rfm1 -G Ninja -DFM1_RFM1_ONLY=ON -DFM1_ONLY_CORES=windsynth
cmake --build build-rfm1 --target rfm1_windsynth rfm1_run
ctest --test-dir build-rfm1 -R '^rfm1_windsynth$'
```

The result is `build-rfm1/rfm1/windsynth-<VERSION>.rfm1`.

No USB audio, no SysEx update session and no live control labels.

The host reads the flash every couple of seconds, which asks the firmware to save. A save silences
the audio for about 46 ms, so `core_windsynth.c` defers it while anything sounds.
