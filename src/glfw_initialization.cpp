#include "glfw_initialization.h"
#include<GLFW/glfw3.h>
#include "precompiled.h"
#include<spdlog/spdlog.h>
namespace veng {

  void glfw_error_callback(std::int32_t error_code, gsl::czstring messege) {

    spdlog::error("GLFW Error {}: {}", error_code, messege);
  }

	GlfwInitialization::GlfwInitialization() {
    glfwSetErrorCallback(glfw_error_callback);
		if (glfwInit() != GLFW_TRUE) {
			std::exit(EXIT_FAILURE);
		}
	}
	GlfwInitialization::~GlfwInitialization() { glfwTerminate(); }



}
