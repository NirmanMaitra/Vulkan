#pragma once

namespace veng {
  class Window {
  public:
    Window(gsl::czstring name, glm::ivec2 size);
    ~Window();
    glm::ivec2 GetWindowSize() const;
    glm::ivec2 GetFrameBufferSize() const;
    bool ShouldClose() const;
    GLFWwindow* GetHandle() const;
  private:
    GLFWwindow* window_;
  };
}
