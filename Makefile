RAYLIB_SRC ?= $(HOME)/raylib/src
BOX2D_DIR  ?= $(HOME)/install/box2d
LIB        := $(RAYLIB_SRC)/libraylib.web.a
BOX2D_LIB  := $(BOX2D_DIR)/build-web/libbox2d.a
OUT        := build/index.html
SRC        := $(shell find src -name "*.c" 2>/dev/null)
DEPS       := $(shell find src resources -type f 2>/dev/null)
CFLAGS     := -Os -Wall -Isrc -I"$(RAYLIB_SRC)" -I"$(BOX2D_DIR)/include" -DPLATFORM_WEB
LDFLAGS    := -sUSE_GLFW=3 --shell-file src/shell.html $(if $(wildcard resources),--preload-file resources)

.PHONY: all dev serve watch clean

all: $(OUT)

$(OUT): $(DEPS) $(LIB) $(BOX2D_LIB)
	@mkdir -p build .staging
	emcc $(SRC) -o .staging/index.html $(CFLAGS) "$(LIB)" "$(BOX2D_LIB)" $(LDFLAGS)
	@cp .staging/index.* build/

# Built once, the first time it's needed
$(BOX2D_LIB):
	@mkdir -p "$(@D)"
	cd "$(@D)" && emcc -Os -msimd128 -msse2 -I"$(BOX2D_DIR)/include" -I"$(BOX2D_DIR)/src" -c "$(BOX2D_DIR)"/src/*.c && emar rcs libbox2d.a *.o

# Build once, then run the server and the file watcher together
dev: all
	@$(MAKE) --no-print-directory -j2 serve watch

# Reloads the browser whenever something in build/ changes
serve:
	npx --yes live-server build --port=8000 --wait=500

# Rebuilds whenever a source file is saved
watch:
	@find src resources -type f 2>/dev/null | entr -n $(MAKE) --no-print-directory

clean:
	rm -rf build .staging