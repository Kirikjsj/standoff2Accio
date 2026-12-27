// language: C++, file: src/hooks.cpp
#include "hooks.h"
#include "proxy.h"
#include "utils.h"
#include "config.h"
#include <cstring>
#include <atomic>
#include <mutex>

namespace hooks {

	namespace gl {
		PFN_glDrawArrays         p_glDrawArrays        = nullptr;
		PFN_glDrawElements       p_glDrawElements      = nullptr;
		PFN_glEnable             p_glEnable            = nullptr;
		PFN_glDisable            p_glDisable           = nullptr;
		PFN_glDepthFunc          p_glDepthFunc         = nullptr;
		PFN_glDepthMask          p_glDepthMask         = nullptr;
		PFN_glPolygonMode        p_glPolygonMode       = nullptr;
		PFN_glGetIntegerv        p_glGetIntegerv       = nullptr;
		PFN_glGetError           p_glGetError          = nullptr;
		PFN_glBlendFunc          p_glBlendFunc         = nullptr;
		PFN_glViewport           p_glViewport          = nullptr;
		PFN_glUseProgram         p_glUseProgram        = nullptr;
		PFN_glGetUniformLocation p_glGetUniformLocation = nullptr;
		PFN_glUniform4f          p_glUniform4f         = nullptr;
		PFN_glUniform4fv         p_glUniform4fv        = nullptr;
		PFN_glUniform3f          p_glUniform3f         = nullptr;
		PFN_glUniform1i          p_glUniform1i         = nullptr;
		PFN_glGetActiveUniform   p_glGetActiveUniform  = nullptr;
		PFN_glGetProgramiv       p_glGetProgramiv      = nullptr;
		PFN_glGetUniformfv       p_glGetUniformfv      = nullptr;
	}

	FrameState g_frame;

	static std::once_flag g_boot_once;

	void init_once() {
		std::call_once(g_boot_once, [] {
			utils::log_init();
			utils::log_line("[hooks] init_once (minimal)");
		});
	}

	void on_context_bound(HDC dc, HGLRC rc) {
		init_once();
		utils::log_line("[hooks] context bound: dc=%p rc=%p", (void*)dc, (void*)rc);
		// TEMP: disabled gui::on_context_bound
		// gui::on_context_bound(dc, rc);
	}

	FARPROC on_get_proc_address(const char* name, FARPROC real) {
		if (!name || !real) return real;
		// TEMP: disabled interception — return real pointer always
		return real;
	}

	void on_draw_elements(unsigned mode, int count, unsigned type, const void* indices) {
		init_once();
		if (gl::p_glDrawElements) gl::p_glDrawElements(mode, count, type, indices);
		else {
			// fallback: resolve on demand
			using FN = void(*)(unsigned, int, unsigned, const void*);
			auto fn = (FN)GetProcAddress(proxy::real_handle(), "glDrawElements");
			if (fn) fn(mode, count, type, indices);
		}
	}

	void on_draw_arrays(unsigned mode, int first, int count) {
		init_once();
		if (gl::p_glDrawArrays) gl::p_glDrawArrays(mode, first, count);
		else {
			using FN = void(*)(unsigned, int, int);
			auto fn = (FN)GetProcAddress(proxy::real_handle(), "glDrawArrays");
			if (fn) fn(mode, first, count);
		}
	}

	void on_swap_pre(HDC dc) {
		init_once();
		// TEMP: disabled viewport query, hotkeys, ImGui render
	}

	void on_swap_post(HDC dc) {
	}

}
