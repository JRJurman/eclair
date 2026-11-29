#include <dragonruby.h>
#include <emscripten.h>

// exposing __stack_pointer so we can load and use variables in web assembly;
// see https://github.com/WebAssembly/tool-conventions/blob/main/DynamicLinking.md#interface-and-usage
EM_JS(void, eclair_boot_stack, (void), { };
	(function () {
		if (wasmImports.__stack_pointer instanceof WebAssembly.Global) {
			return;
		}

		var size = 64 * 1024;
		var base = _malloc(size);
		wasmImports.__stack_pointer = new WebAssembly.Global({ value: "i32", mutable: true }, base + size);
	})();
	(function () {})
);

DRB_FFI_EXPORT void drb_register_c_extensions_with_api(mrb_state *state, struct drb_api_t *api) {
}
