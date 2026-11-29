#include <dragonruby.h>
#include <emscripten.h>

// changing the web template so the main canvas is exposed as a focusable web canvas;
// required for some screen readers that would otherwise ignore the canvas
static void setup_focusable_canvas(void) {
	MAIN_THREAD_EM_ASM({
		var c = document.getElementById("canvas");
		if (!c) {
			console.error("canvas not found!");
			return;
		}
		c.setAttribute("role", "application");
		c.tabIndex = 0;
		c.focus();
	});
}

DRB_FFI_EXPORT void drb_register_c_extensions_with_api(mrb_state *state, struct drb_api_t *api) {
	setup_focusable_canvas();
}
