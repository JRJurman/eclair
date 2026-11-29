/*
 * eclair - Web backend: ariaNotify (screen reader), Web Speech (synthesizer)
 * Copyright (c) 2026 Jesse Jurman. zlib license - see LICENSE.md
 */

#include "eclair_backend.h"

#if defined(__EMSCRIPTEN__)

#include <emscripten.h>

/* ---------------------------------------------------------------
 * lifecycle
 * --------------------------------------------------------------- */

bool eclair_platform_init(void) {
	// run this in the main thread
	MAIN_THREAD_EM_ASM({
		globalThis.eclairWeb = globalThis.eclairWeb || ({
			rate: 1.0,
			volume: 1.0,
		});
	});
	return true;
}

void eclair_platform_shutdown(void) {
	// nothing to do here
}

/* ---------------------------------------------------------------
 * screen reader route - ariaNotify
 * --------------------------------------------------------------- */

bool eclair_sr_available(void) {
	// check if aria notify is available
	// (note, this doesn't technically tell us if a screen reader is running, just if we could talk to one)
	return MAIN_THREAD_EM_ASM_INT({
		return (typeof document.ariaNotify === "function") ? 1 : 0;
	});
}

bool eclair_sr_speak(const char *utf8, bool interrupt) {
	return MAIN_THREAD_EM_ASM_INT({
		try {
			document.ariaNotify(UTF8ToString($0), { priority: $1 ? "high" : "normal" });
			return 1;
		} catch (e) {
			return 0;
		}
	}, utf8, interrupt);
}

bool eclair_sr_stop(void) {
	// no-op
	return true;
}

const char *eclair_sr_name(void) {
	return "ariaNotify";
}

/* ---------------------------------------------------------------
 * synthesizer route - Web Speech
 * --------------------------------------------------------------- */

bool eclair_synth_available(void) {
	return MAIN_THREAD_EM_ASM_INT({
		return (typeof speechSynthesis !== "undefined") ? 1 : 0;
	});
}

bool eclair_synth_speak(const char *utf8, bool interrupt) {
	return MAIN_THREAD_EM_ASM_INT({
		if (typeof speechSynthesis === "undefined") {
			return 0;
		}

		try {
			if ($1) {
				speechSynthesis.cancel();
			}

			var utterance = new SpeechSynthesisUtterance(UTF8ToString($0));
			utterance.rate = eclairWeb.rate;
			utterance.volume = eclairWeb.volume;

			speechSynthesis.speak(utterance);
			return 1;
		} catch (e) {
			return 0;
		}
	}, utf8, interrupt);
}

bool eclair_synth_stop(void) {
	return MAIN_THREAD_EM_ASM_INT({
		if (typeof speechSynthesis === "undefined") {
			return 0;
		}

		speechSynthesis.cancel();
		return 1;
	});
}

/* SpeechSynthesisUtterance.rate is already a speed multiplier (0.1 to 10, 1.0 is normal),
 * so eclair's range passes straight through (note: measured speeds vary by voice and browser) */
void eclair_synth_set_rate(float rate) {
	MAIN_THREAD_EM_ASM({
		globalThis.eclairWeb.rate = $0;
	}, rate);
}

void eclair_synth_set_volume(float volume) {
	MAIN_THREAD_EM_ASM({
		globalThis.eclairWeb.volume = $0;
	}, volume);
}

const char *eclair_synth_name(void) {
	return "Web Speech";
}

#else
// Not an emscripten platform
#endif /* __EMSCRIPTEN__ */
