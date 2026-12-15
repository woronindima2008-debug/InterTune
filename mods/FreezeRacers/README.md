# FreezeRacers

Standalone ASI plugin for **Need for Speed: Most Wanted (2005), retail v1.3**.

## Behavior

- Press **X** to freeze AI race opponents.
- Press **X** again to let them move.
- The player car is not targeted.
- The plugin filters by the game's Racer driver class; police and traffic are not intentionally targeted.
- The game is not paused.

## Install

1. Build the GitHub Actions workflow named **FreezeRacers — build ASI**.
2. Download the `FreezeRacers-ASI` artifact.
3. Extract `FreezeRacers.asi` into the folder containing `speed.exe`.
4. Make sure an ASI Loader is installed.

## Notes

This plugin targets the retail 32-bit v1.3 executable. It uses the SDK's game-thread input-poll hook so vehicle memory is only accessed from the game thread. The first build is a test build: verify it in a race before relying on it. If the game fails to load or racers are not affected, remove `FreezeRacers.asi` from the game folder.


Build workflow trigger check: updated on 2026-12-15.
