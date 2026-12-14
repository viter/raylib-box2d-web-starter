# raylib-box2d-web-starter

A small starting point for [raylib](https://www.raylib.com) + [Box2D](https://box2d.org) games that run in the browser, with automatic rebuild and page reload.

## Requirements

- [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) (emsdk), activated in your shell
- raylib built for the web (`libraylib.web.a` in `raylib/src`)
- Box2D 3.2.0 source code
- `git`, `make`, and `entr` for file watching
- `npx` (included with Node.js)

## Setup

Add these to your shell config (for example `~/.bashrc` or `~/.zshrc`), adjusting the paths:

```sh
source "$HOME/install/emsdk/emsdk_env.sh"
export RAYLIB_SRC="$HOME/path/to/raylib/src"
export BOX2D_DIR="$HOME/box2d"
```

Build raylib for the web once:

```sh
cd "$RAYLIB_SRC"
rm -f *.o libraylib.web.a
make PLATFORM=PLATFORM_WEB -B
ls libraylib*.a
```

If the library is named `libraylib.a`, rename it to `libraylib.web.a`.

Download Box2D once:

```sh
git clone --branch v3.2.0 --depth 1 https://github.com/erincatto/box2d.git "$BOX2D_DIR"
```

You don't need to build it yourself. The first `make` compiles it into `$BOX2D_DIR/build-web/libbox2d.a`, and later builds and projects reuse that file.

## Usage

| Command      | What it does                                              |
| ------------ | --------------------------------------------------------- |
| `make`       | Build into `build/`                                       |
| `make dev`   | Build, serve on http://localhost:8000 and watch           |
| `make clean` | Delete `build/` and `.staging/` (keeps the Box2D library) |

Press `Ctrl+C` to stop `make dev`. Restart it after adding new files so they get watched.

## Box2D notes

- Box2D works best in meters. Keep the pixels-per-meter (`PPM`) conversion in one place.
- `b2MakeBox` takes half-width and half-height.
- After updating Box2D or Emscripten, delete `$BOX2D_DIR/build-web` so the library gets rebuilt.

## New project from this template

```sh
mkdir ~/my-game
cp -r ~/raylib-box2d-web-starter/{Makefile,README.md,src,resources,.gitignore} ~/my-game/
```

## Layout

```
.
├── Makefile
├── .staging/    temporary build output (do not edit)
├── src/         C sources and headers
├── resources/   assets, bundled into the build
└── build/       generated output (do not edit)
```

Load assets with paths such as `resources/player.png`.

The main loop uses `emscripten_set_main_loop`, so this template targets the web only.
