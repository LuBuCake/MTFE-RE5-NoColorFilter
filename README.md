No Color Filter
===============

A **Resident Evil 5** plugin for [MTFE](https://github.com/LuBuCake/MTFE) that removes the game's **green color filter**.

Every stage grades the picture with its own color correction, which gives the game its green/teal look. This plugin turns that grading off, in gameplay and in cutscenes. The screen filters of Bonus Features still work: with one of them selected, the plugin does nothing and they look as in the game.

## Features

* **No grading** (default): the color correction is off, colors as rendered.
* **No tint**: only the color cast goes; contrast and saturation stay as the game sets them.
* **Screen filters untouched**: the Bonus Features filters look as in the game.
* **Settings in the game's menu**: Play Game > Special Settings > Mods > No Color Filter.

## How It Works

Each viewport draws the stage's grading through a `uColorCorrectFilter`: a color matrix built every frame from the stage's correctors, three tone curves and a gamma. The plugin hooks its draw function (vtable slot 9, keeping any other hook in the chain) and, when the screen filter in effect is the normal one, rewrites the matrix, the curves and the gamma right before the game draws them. Cutscenes turn the stage's grading off and create a `uColorCorrectFilter` of their own; the plugin handles that one the same way. The engine details are in [CommonLibRE5](https://github.com/LuBuCake/CommonLibRE5) (`include/RE/Game/ColorFilter.h`).

## Requirements

* Resident Evil 5 (Steam, Gold Edition, version 1.2.0).
* [MTFE](https://github.com/LuBuCake/MTFE) 1.1 or newer.

## Installing

1. Install MTFE.
2. Copy `NoColorFilter.dll` into `<game>\MTFE\Plugins\`.
3. Settings: Play Game > Special Settings > Mods > No Color Filter, saved in `<game>\MTFE\Config\NoColorFilter.ini`. Log: `<game>\MTFE\Logs\NoColorFilter.log`.

| Setting | Default | |
| --- | --- | --- |
| `bEnabled` | 1 | 0 = the game's own colors |
| `iMode` | 0 | 0 = no grading, 1 = no tint |

## Building

### Pre-requisites

* [Visual Studio](https://visualstudio.microsoft.com/) with the *Desktop development with C++* workload (MSVC x86) and the Windows SDK 10.0.26100.
* [XMake](https://xmake.io) 3.0 or newer.
* [CommonLibRE5](https://github.com/LuBuCake/CommonLibRE5), included as a submodule in `lib\commonlibre5`. Clone with
  submodules:

```
git clone --recursive https://github.com/LuBuCake/MTFE-RE5-NoColorFilter
```

  (or `git submodule update --init` in a clone made without them). To build against another copy of the library,
  add `--commonlibre5=<path>` to the `xmake f` line.

### Building

From a PowerShell or Developer prompt in this folder:

```
xmake f -y -p windows -a x86 -m releasedbg --vs_sdkver=10.0.26100.0
xmake build
```

The plugin is `build\windows\x86\releasedbg\NoColorFilter.dll`.

## License

[GPL-3.0](LICENSE).
