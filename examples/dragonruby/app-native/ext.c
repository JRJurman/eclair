#include <dragonruby.h>
#include <eclair/eclair.h>

static drb_api_t *drb_api;

static mrb_value speak(mrb_state *mrb, mrb_value self) {
	const char *text;
  mrb_bool interrupt = 1;
  drb_api->mrb_get_args(mrb, "z|b", &text, &interrupt);

	eclair_error status = eclair_speak(text, interrupt);

  return drb_api->mrb_str_new_cstr(mrb, eclair_error_string(status));
}

static mrb_value stop(mrb_state *mrb, mrb_value self) {
	eclair_error status = eclair_stop();
  return drb_api->mrb_str_new_cstr(mrb, eclair_error_string(status));
}

static mrb_value set_route(mrb_state *mrb, mrb_value self) {
	mrb_sym symbol;
  drb_api->mrb_get_args(mrb, "n", &symbol);

	eclair_route route;
	if (symbol == drb_api->mrb_intern_cstr(mrb, "off")) {
		route = ECLAIR_ROUTE_OFF;
	} else if (symbol == drb_api->mrb_intern_cstr(mrb, "prefer_screen_reader")) {
		route = ECLAIR_ROUTE_PREFER_SCREEN_READER;
	} else if (symbol == drb_api->mrb_intern_cstr(mrb, "screen_reader_only")) {
		route = ECLAIR_ROUTE_SCREEN_READER_ONLY;
	} else if (symbol == drb_api->mrb_intern_cstr(mrb, "synthesizer_only")) {
		route = ECLAIR_ROUTE_SYNTHESIZER_ONLY;
	} else {
		// invalid route, do nothing (for now)
		return drb_api->mrb_nil_value();
	}

	eclair_set_route(route);
  return drb_api->mrb_nil_value();
}

static mrb_value set_rate(mrb_state *mrb, mrb_value self) {
  mrb_float rate;
  drb_api->mrb_get_args(mrb, "f", &rate);

	eclair_set_rate(rate);
  return drb_api->mrb_nil_value();
}

static mrb_value set_volume(mrb_state *mrb, mrb_value self) {
  mrb_float volume;
  drb_api->mrb_get_args(mrb, "f", &volume);

	eclair_set_volume(volume);
  return drb_api->mrb_nil_value();
}

static mrb_value current_output(mrb_state *mrb, mrb_value self) {
	eclair_output output = eclair_current_output();
	mrb_sym symbol;
	if (output == ECLAIR_OUTPUT_NONE) {
		symbol = drb_api->mrb_intern_cstr(mrb, "none");
		return drb_api->mrb_symbol_value(symbol);
	} else if (output == ECLAIR_OUTPUT_SCREEN_READER) {
		symbol = drb_api->mrb_intern_cstr(mrb, "screen_reader");
		return drb_api->mrb_symbol_value(symbol);
	} else if (output == ECLAIR_OUTPUT_SYNTHESIZER) {
		symbol = drb_api->mrb_intern_cstr(mrb, "synthesizer");
		return drb_api->mrb_symbol_value(symbol);
	}

  return drb_api->mrb_nil_value();
}

static mrb_value backend_name(mrb_state *mrb, mrb_value self) {
	const char *backend = eclair_backend_name();
	if (backend == NULL) {
		return drb_api->mrb_nil_value();
	}
  return drb_api->mrb_str_new_cstr(mrb, backend);
}


static void on_vm_close(mrb_state *mrb) {
	eclair_shutdown();
}

DRB_FFI_EXPORT
void drb_register_c_extensions_with_api(mrb_state *state, struct drb_api_t *api) {
  drb_api = api;

	// initialize eclair on loading this extension
	eclair_init();

	// module definition
  struct RClass *FFI = drb_api->mrb_module_get(state, "FFI");
  struct RClass *module = drb_api->mrb_define_module_under(state, FFI, "Eclair");

	// function definitions
  drb_api->mrb_define_module_function(state, module, "speak", speak, MRB_ARGS_ARG(1, 1));
  drb_api->mrb_define_module_function(state, module, "stop", stop, MRB_ARGS_NONE());
  drb_api->mrb_define_module_function(state, module, "set_route", set_route, MRB_ARGS_REQ(1));
  drb_api->mrb_define_module_function(state, module, "set_rate", set_rate, MRB_ARGS_REQ(1));
  drb_api->mrb_define_module_function(state, module, "set_volume", set_volume, MRB_ARGS_REQ(1));
  drb_api->mrb_define_module_function(state, module, "current_output", current_output, MRB_ARGS_NONE());
  drb_api->mrb_define_module_function(state, module, "backend_name", backend_name, MRB_ARGS_NONE());

	// close eclair when we exit
	drb_api->mrb_state_atexit(state, on_vm_close);
}
