# NOTE - this requires emcc (Emscripten gcc/clang-like replacement + linker) 5.0.4

# run from inside mygame folder
mkdir -p native/emscripten-wasm

# boot.wasm - DragonRuby web workaround, must load before eclair
emcc -Os -sSIDE_MODULE=1 -pthread \
  -isystem ../include \
  app-native/boot.c \
  -o native/emscripten-wasm/boot.wasm

emcc -Os -sSIDE_MODULE=1 -pthread \
  -isystem ../include \
  app-native/canvas.c \
  -o native/emscripten-wasm/canvas.wasm

# eclair.wasm - eclair extension
emcc -Os -sSIDE_MODULE=1 -pthread -std=gnu99 -DMRB_INT64 \
  -isystem ../include -I app-native \
  app-native/eclair_bindings.c \
  app-native/eclair/eclair.c \
  app-native/eclair/eclair_web.c \
  -o native/emscripten-wasm/eclair.wasm
