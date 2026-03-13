#pragma once

#include<vulkan/vulkan.h>
#include<GLFW/glfw3.h>
#include "glfw_window.h"

namespace veng {
  class Graphics final {
    public:
      Graphics(gsl::not_null<Window*> window);
      ~Graphics();
    private:
      struct QueueFamilyIndecies {
        std::optional<std::uint32_t> graphic_family = std::nullopt;
        std::optional<std::uint32_t> presentation_family = std::nullopt;
        bool isValid() const {
          return graphic_family.has_value()   && presentation_family.has_value();
        }
      };

      struct SwapChainProperties {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> present_modes;

        bool isValid() {
          return !formats.empty() && !present_modes.empty();
        }
      };

      //for initialization 
      void InitializeVulkan();
      void CreateInstance();
      void SetupDebugMessenger();
      void PickPhysicalDevice();
      void CreateLogicalDeviceAndQueues();
      void CreateSurface();
      void CreateSwapChain();
      void CreateImageViews();
      void CreateRenderPass();
      void CreateGraphicsPipeline();
      void CreateFramebuffers();
      void CreateCommandPool();
      void CreateCommandBuffer();

      //for Rendering
      void BeginCommands(std::uint32_t current_image_index);
      void RederTrinagle();
      void EndCommands();


      std::vector<gsl::czstring> GetRequiredInstanceExtension();
      static gsl::span<gsl::czstring> GetSuggestedInstanceExtension();
      static std::vector<VkExtensionProperties> GetSupportedInstanceExtension();
      static bool AreAllExtensionsSupported(gsl::span < gsl::czstring > extensions);

      static std::vector<VkLayerProperties> GetSupportedValidationLyers();
      static bool AreAllLayersSupported(gsl::span<gsl::czstring> layers);
      std::vector< VkPhysicalDevice> GetAvailableDevices();

      QueueFamilyIndecies FindQueueFamilies(VkPhysicalDevice device);
      SwapChainProperties GetSwapChainProperties(VkPhysicalDevice device);
      bool isDeviceSuitable(VkPhysicalDevice physical_device);
      bool AreAllDeviceExtensionsSupported(VkPhysicalDevice physical_device);

      std::vector<VkExtensionProperties> GetAvailableExtension(VkPhysicalDevice physical_device);

      VkSurfaceFormatKHR  ChooseSwapSurfaceFormat(gsl::span<VkSurfaceFormatKHR> format);
      VkPresentModeKHR  ChooseSwapPresentMode(gsl::span<VkPresentModeKHR> mode);
      VkExtent2D  ChooseSwapExtend(const VkSurfaceCapabilitiesKHR&  capabilities);
      std::uint32_t ChooseImageCount(const VkSurfaceCapabilitiesKHR& capabilities);


      VkShaderModule CreateShaderModule(gsl::span<std::uint8_t> buffer);


      VkViewport GetViewport();
      VkRect2D GetScissors();



      std::array<gsl::czstring,1> required_device_extension = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
      };
      //std::array<gsl::
      VkInstance instance_= VK_NULL_HANDLE;;
      VkPhysicalDevice physical_device_= VK_NULL_HANDLE;;
      VkDevice logicaldevice_= VK_NULL_HANDLE;;
      VkQueue graphic_queue_ = VK_NULL_HANDLE;
      VkQueue present_queue_ = VK_NULL_HANDLE;
      VkSurfaceKHR surface_ = VK_NULL_HANDLE;
      VkSwapchainKHR swap_chain_ = VK_NULL_HANDLE;
      VkSurfaceFormatKHR surface_format_;
      VkPresentModeKHR present_mode_;
      VkExtent2D extent_;


      std::vector<VkImage> swap_chain_images_;
      std::vector<VkImageView> swap_chain_image_views_;
      std::vector<VkFramebuffer> swap_chain_framebuffers_;




      VkPipelineLayout pipeline_layout_= VK_NULL_HANDLE;
      VkRenderPass render_pass_=VK_NULL_HANDLE;
      VkPipeline pipeline_ = VK_NULL_HANDLE;

      VkCommandPool command_pool_= VK_NULL_HANDLE;
      VkCommandBuffer command_buffer_= VK_NULL_HANDLE;

      gsl::not_null<Window*> window_;
      VkDebugUtilsMessengerEXT debug_messenger_;
      bool validation_enabled_ = false;
  };
}
