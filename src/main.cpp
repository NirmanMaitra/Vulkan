#include "glfw_initialization.h"
#include "glfw_monitor.h"
#include "glfw_window.h"
#include "precompiled.h"
#include "graphics.h"

std::int32_t main(std::int32_t argc, gsl::zstring* argv)
{
	const veng::GlfwInitialization glfw;
  veng::Window window("Vulkan Engine", { 800,600 });

  gsl::span<GLFWmonitor*> monitors= veng::GetMonitors();

  if (monitors.size() > 1) {veng::MoveWindowToMonitor(window.GetHandle(), monitors[1]);}
  else{veng::MoveWindowToMonitor(window.GetHandle(), monitors[0]);}

  veng::Graphics graphics(&window);


  while (!window.ShouldClose()){ glfwPollEvents(); }

	return EXIT_SUCCESS;
}
