#include "graphics.h"
#include "precompiled.h"
#include<iostream>
#include<spdlog/spdlog.h>
#include "glfw_window.h"
#include<set>
#pragma region VK_FUNCTIONS_EXT_IMP
VKAPI_ATTR VkResult VKAPI_CALL vkCreateDebugUtilsMessengerEXT(
  VkInstance instance,
  const VkDebugUtilsMessengerCreateInfoEXT* info,
  const VkAllocationCallbacks* allocator,
  VkDebugUtilsMessengerEXT* debug_messenger)
{
  PFN_vkCreateDebugUtilsMessengerEXT function = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT"));

  if(function!=nullptr)
      {
    return function(instance, info, allocator, debug_messenger);
  }
  else
  {
    return VK_ERROR_EXTENSION_NOT_PRESENT;
  }
}

VKAPI_ATTR void  VKAPI_CALL vkDestroyDebugUtilsMessengerEXT(
  VkInstance instance,
  VkDebugUtilsMessengerEXT debug_messenger,
  const VkAllocationCallbacks* allocator)
{
  PFN_vkDestroyDebugUtilsMessengerEXT function = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT"));

  if (function != nullptr)
  {
   function(instance, debug_messenger, allocator);
  }
}
#pragma endregion


namespace veng {

#pragma region VALIDATION_LAYERS

  static VKAPI_ATTR VkBool32 VKAPI_CALL ValidationCallBack(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT type,
    const VkDebugUtilsMessengerCallbackDataEXT* callback_data,
    void* user_data)
  {
    if (severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT) {
      spdlog::warn("Vulkan Validation: {}", callback_data->pMessage);
    }
    else
    {
      spdlog::error("Vulkan Error: {}", callback_data->pMessage);
    }

    return VK_FALSE;
  }
  static VkDebugUtilsMessengerCreateInfoEXT GetCreateMessengerInfo() {
    VkDebugUtilsMessengerCreateInfoEXT creation_info = {};
    creation_info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;

    /*creation_info.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                    VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT; 

    creation_info.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;*/

    creation_info.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;

    creation_info.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;

    creation_info.pfnUserCallback = ValidationCallBack;
    creation_info.pUserData = nullptr;

    return creation_info;
  }
  void Graphics::SetupDebugMessenger() {
    if (!validation_enabled_) {
      return;
    }
    VkDebugUtilsMessengerCreateInfoEXT info = GetCreateMessengerInfo();
    VkResult result = vkCreateDebugUtilsMessengerEXT(instance_, &info, nullptr, &debug_messenger_);
    if (result != VK_SUCCESS)
    {
      spdlog::error("Cannot create debug messenger");
      return;
    }
  }
#pragma endregion

#pragma region EXTENSIONS_LAYERS_AND_INSTANCE_CREATION

  void Graphics::CreateInstance() {
    /*typedef struct VkApplicationInfo {
      VkStructureType    sType;
      const void* pNext;
      const char* pApplicationName;
      uint32_t           applicationVersion;
      const char* pEngineName;
      uint32_t           engineVersion;
      uint32_t           apiVersion;
    } VkApplicationInfo;*/

    std::array<gsl::czstring, 1> validation_layers = { "VK_LAYER_KHRONOS_validation" };
    if (!AreAllLayersSupported(validation_layers)) {
      validation_enabled_ = false;
    }
    std::vector<gsl::czstring> required_extensions = GetRequiredInstanceExtension();

    VkApplicationInfo app_info = {};
    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.pNext = nullptr;
    app_info.pApplicationName = "Tutorial";
    app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.pEngineName = "VEng";
    app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.apiVersion = VK_API_VERSION_1_0;


    VkDebugUtilsMessengerCreateInfoEXT messenger_creation_info = GetCreateMessengerInfo();

    VkInstanceCreateInfo instance_creation_info = {};
    instance_creation_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_creation_info.pNext = nullptr;
    instance_creation_info.pApplicationInfo = &app_info;
    instance_creation_info.enabledExtensionCount = required_extensions.size();
    instance_creation_info.ppEnabledExtensionNames = required_extensions.data();
    //instance_creation_info.ppEnabledExtensionNames = nullptr;
    if (validation_enabled_) {
      instance_creation_info.pNext = &messenger_creation_info;
      instance_creation_info.enabledLayerCount = validation_layers.size();
      instance_creation_info.ppEnabledLayerNames = validation_layers.data();
    }
    else {
      instance_creation_info.enabledLayerCount = 0;
      instance_creation_info.ppEnabledLayerNames = nullptr;
    }
    VkResult result = vkCreateInstance(&instance_creation_info, nullptr, &instance_);
    if (result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);
  }
  gsl::span<gsl::czstring> Graphics::GetSuggestedInstanceExtension() {
    std::uint32_t glfw_extension_count = 0;
    gsl::czstring* glfw_extensions;
    glfw_extensions = glfwGetRequiredInstanceExtensions(&glfw_extension_count);
    return { glfw_extensions,glfw_extension_count };
  }
  std::vector<gsl::czstring> Graphics::GetRequiredInstanceExtension() {
    gsl::span<gsl::czstring> suggested_extensions = GetSuggestedInstanceExtension();
    std::vector<gsl::czstring> required_extesions(suggested_extensions.size());
    std::copy(suggested_extensions.begin(), suggested_extensions.end(), required_extesions.begin());

    if (validation_enabled_) {
      required_extesions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    }

    if (!AreAllExtensionsSupported(required_extesions))
    {
      std::exit(EXIT_FAILURE);
    }
    return required_extesions;
  }

  std::vector<VkExtensionProperties> Graphics::GetSupportedInstanceExtension() {
    std::uint32_t count;
    vkEnumerateInstanceExtensionProperties(nullptr, &count, nullptr);
    if (count == 0)
      return {};

    std::vector<VkExtensionProperties> properties(count);
    vkEnumerateInstanceExtensionProperties(nullptr, &count, properties.data());
    return properties;
  }
  bool ExtensionMatchesName(gsl::czstring name, const VkExtensionProperties& properties)
  {
    return veng::streq(properties.extensionName, name);
  }
  bool IsExtensionSupported(gsl::span<VkExtensionProperties> extension, gsl::czstring name) {
    return std::any_of(
      extension.begin(), extension.end(),
      std::bind_front(ExtensionMatchesName, name));
  }
  bool Graphics::AreAllExtensionsSupported(gsl::span< gsl::czstring> extensions)
  {
    std::vector<VkExtensionProperties> supported_extensions = GetSupportedInstanceExtension();

    return std::all_of(extensions.begin(), extensions.end(), std::bind_front(IsExtensionSupported, supported_extensions));
  }
  std::vector<VkLayerProperties> Graphics::GetSupportedValidationLyers() {
    std::uint32_t count;
    vkEnumerateInstanceLayerProperties(&count, nullptr);
    if (count == 0)
      return {};

    std::vector<VkLayerProperties> properties(count);
    vkEnumerateInstanceLayerProperties(&count, properties.data());
    return properties;
  }
  bool LayerMatchesName(gsl::czstring name, const VkLayerProperties& properties)
  {
    return veng::streq(properties.layerName, name);
  }
  bool IsLayerSupported(gsl::span<VkLayerProperties> layers, gsl::czstring name) {
    return std::any_of(
      layers.begin(), layers.end(),
      std::bind_front(LayerMatchesName, name));
  }
  bool Graphics::AreAllLayersSupported(gsl::span<gsl::czstring> layers) {
    std::vector<VkLayerProperties> supported_layers = GetSupportedValidationLyers();

    return std::all_of(layers.begin(), layers.end(), std::bind_front(IsLayerSupported, supported_layers));
  }
#pragma endregion

#pragma region DEVICES_AND_QUEUES
  Graphics::QueueFamilyIndecies Graphics::FindQueueFamilies(VkPhysicalDevice device) {

    std::uint32_t queue_family_count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count,nullptr);

  std::vector<VkQueueFamilyProperties> families(queue_family_count);
  vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count, families.data());

  auto graphics_family_it = std::find_if(families.begin(), families.end(), [](const VkQueueFamilyProperties& props) {
    return props.queueFlags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_TRANSFER_BIT);
    });

  QueueFamilyIndecies result;
  result.graphic_family = graphics_family_it - families.begin();

  for (std::uint32_t i = 0; i < families.size(); i++)
  {
    VkBool32 has_presentation_support = false;
    vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface_, &has_presentation_support);
    if (has_presentation_support) {
      result.presentation_family = i;
      break;
    }
    
  }

  return result;

  }

  Graphics::SwapChainProperties Graphics::GetSwapChainProperties(VkPhysicalDevice device) {
    SwapChainProperties properties;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface_, &properties.capabilities);

    std::uint32_t format_count;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface_, &format_count, nullptr);
    properties.formats.resize(format_count);
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface_, &format_count, properties.formats.data());


    std::uint32_t present_mode_count;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface_, &present_mode_count, nullptr);
    properties.present_modes.resize(present_mode_count);
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface_, &present_mode_count, properties.present_modes.data());

    return properties;
  }

  std::vector<VkExtensionProperties> Graphics::GetAvailableExtension(VkPhysicalDevice physical_device)
  {
    std::uint32_t available_extension_count;
    vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &available_extension_count, nullptr);

    std::vector<VkExtensionProperties> available_extension(available_extension_count);
    vkEnumerateDeviceExtensionProperties(physical_device, nullptr, &available_extension_count, available_extension.data());

    return available_extension;
  }

  bool isDeviceExtensionWithinList(std::vector<VkExtensionProperties> available_extension, gsl::czstring name)
  {
    return std::any_of(available_extension.begin(), available_extension.end(), [name](const VkExtensionProperties& props) {
      return veng::streq(props.extensionName, name);
      });
  }
  bool Graphics::AreAllDeviceExtensionsSupported(VkPhysicalDevice physical_device) {

    std::vector<VkExtensionProperties> available_extension = GetAvailableExtension(physical_device);

    return std::all_of(required_device_extension.begin(), required_device_extension.end(),
      std::bind_front(isDeviceExtensionWithinList,available_extension));
  }
  bool Graphics::isDeviceSuitable(VkPhysicalDevice physical_device) {
    QueueFamilyIndecies families= FindQueueFamilies(physical_device);
    SwapChainProperties swapChains = GetSwapChainProperties(physical_device);
    return families.isValid() && AreAllDeviceExtensionsSupported(physical_device) && swapChains.isValid() ;
  }
  void Graphics::PickPhysicalDevice() {
    std::vector<VkPhysicalDevice> devices = GetAvailableDevices();
    std::erase_if(devices,std::not_fn (std::bind_front(&Graphics::isDeviceSuitable,this)));

    if(devices.empty())
    {
      spdlog::error("No Vulkan compatible device found");
      std::exit(EXIT_FAILURE);
    }
    physical_device_ = devices[0];
  }

  std::vector< VkPhysicalDevice> Graphics::GetAvailableDevices() {
    std:uint32_t device_count;
    vkEnumeratePhysicalDevices(instance_, &device_count, nullptr);

    if (device_count == 0)
      return {};

    std::vector<VkPhysicalDevice> devices(device_count);
    vkEnumeratePhysicalDevices(instance_, &device_count, devices.data());

    return devices;
  }

  void Graphics::CreateLogicalDeviceAndQueues() {
    QueueFamilyIndecies picked_device_families = FindQueueFamilies(physical_device_);

    if (!picked_device_families.isValid())
      std::exit(EXIT_FAILURE);


    std::set<std::uint32_t> unique_queue_families = {
      picked_device_families.graphic_family.value(),
    picked_device_families.presentation_family.value()
    };

    std::float_t queue_priority = 1.0f;

    std::vector<VkDeviceQueueCreateInfo> queue_create_info;
    for (std::uint32_t unique_queue_family : unique_queue_families)
    {

      VkDeviceQueueCreateInfo queue_info = {};
      queue_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
      queue_info.queueFamilyIndex = picked_device_families.graphic_family.value();
      queue_info.queueCount = 1;
      queue_info.pQueuePriorities = &queue_priority;
      queue_create_info.push_back(queue_info);
    }
    
    VkPhysicalDeviceFeatures required_feature = {};

    VkDeviceCreateInfo device_info = {};
    device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    device_info.queueCreateInfoCount = 1;
    device_info.pQueueCreateInfos = queue_create_info.data();
    device_info.pEnabledFeatures = &required_feature;
    device_info.enabledExtensionCount = required_device_extension.size();
    device_info.ppEnabledExtensionNames = required_device_extension.data();
    device_info.enabledLayerCount = 0;

    VkResult result = vkCreateDevice(physical_device_,&device_info,nullptr, &logicaldevice_);

    if (result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);

    vkGetDeviceQueue(logicaldevice_, picked_device_families.graphic_family.value(), 0, &graphic_queue_);
    vkGetDeviceQueue(logicaldevice_, picked_device_families.presentation_family.value(), 0, &present_queue_);


  }
#pragma endregion

#pragma region PRESENTATION
  void Graphics::CreateSurface() {
    VkResult result = glfwCreateWindowSurface(instance_, window_->GetHandle(), nullptr, &surface_);
    if (result != VK_SUCCESS)
    {
      std::exit(EXIT_FAILURE);
    }
  }

  bool isRgbaTypeFormat(const VkSurfaceFormatKHR& format_properties)
  {
    return format_properties.format == VK_FORMAT_R8G8B8A8_SRGB || format_properties.format==VK_FORMAT_B8G8R8A8_SRGB;
  }
  bool isSrgbColorSpace(const VkSurfaceFormatKHR& format_properties)
  {
    return format_properties.colorSpace == VK_COLORSPACE_SRGB_NONLINEAR_KHR;
  }

  bool isCorrecFormat(const VkSurfaceFormatKHR& format_properties)
  {
    return isRgbaTypeFormat(format_properties) && isSrgbColorSpace(format_properties);
  }

  VkSurfaceFormatKHR Graphics::ChooseSwapSurfaceFormat(gsl::span<VkSurfaceFormatKHR> formats)
  {
    if (formats.size() == 1 && formats[0].format == VK_FORMAT_UNDEFINED)
    {
      return { VkFormat::VK_FORMAT_R8G8B8A8_SRGB , VkColorSpaceKHR::VK_COLORSPACE_SRGB_NONLINEAR_KHR };
    }

    auto it = std::find_if(formats.begin(), formats.end(), isCorrecFormat);

    if (it != formats.end())
      return *it;

    return formats[0];
  }

  bool isMailBoxPresentMode(const VkPresentModeKHR& mode)
  {
    return mode == VK_PRESENT_MODE_MAILBOX_KHR;
  }
  VkPresentModeKHR Graphics::ChooseSwapPresentMode(gsl::span<VkPresentModeKHR> present_mode)
  { 

    if (std::any_of(present_mode.begin(), present_mode.end(), isMailBoxPresentMode))
    {
      return VK_PRESENT_MODE_MAILBOX_KHR;
    }

    return VK_PRESENT_MODE_FIFO_KHR;
  }
  VkExtent2D Graphics::ChooseSwapExtend(const VkSurfaceCapabilitiesKHR& capabilities)
  {
  std:uint32_t kInvalidSize = std::numeric_limits<std::uint32_t>::max();

    if (capabilities.currentExtent.width != kInvalidSize)
      return capabilities.currentExtent;
    else
    {
      glm::ivec2 size = window_->GetFrameBufferSize();
      VkExtent2D actual_extent = {
        static_cast <uint32_t>(size.x),
        static_cast <uint32_t>(size.y),
      };

      actual_extent.width = std::clamp(actual_extent.width,
        capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
      actual_extent.height = std::clamp(actual_extent.height, capabilities.minImageExtent.height,
        capabilities.maxImageExtent.height);

      return actual_extent;
    }
  }

  std::uint32_t Graphics::ChooseImageCount(const VkSurfaceCapabilitiesKHR& capabilities) {

    std::uint32_t image_count = capabilities.minImageCount + 1;
    if (capabilities.maxImageCount > 0 && capabilities.maxImageCount < image_count)
    {
      image_count = capabilities.maxImageCount;
    }
    return image_count;
  }
  void Graphics::CreateSwapChain()
  {
    SwapChainProperties swapChains = GetSwapChainProperties(physical_device_);


    surface_format_ = ChooseSwapSurfaceFormat(swapChains.formats);
    present_mode_ = ChooseSwapPresentMode(swapChains.present_modes);
    extent_ = ChooseSwapExtend(swapChains.capabilities);

    std::uint32_t image_count = ChooseImageCount(swapChains.capabilities);


    VkSwapchainCreateInfoKHR swapchain_info = {};
    swapchain_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    swapchain_info.surface = surface_;
    swapchain_info.minImageCount = image_count;
    swapchain_info.imageFormat = surface_format_.format;
    swapchain_info.imageColorSpace = surface_format_.colorSpace;
    swapchain_info.imageExtent = extent_;
    swapchain_info.imageArrayLayers = 1;
    swapchain_info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    swapchain_info.presentMode = present_mode_;
    swapchain_info.preTransform = swapChains.capabilities.currentTransform;
    swapchain_info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    swapchain_info.clipped = VK_TRUE;
    swapchain_info.oldSwapchain = VK_NULL_HANDLE;

    QueueFamilyIndecies indices = FindQueueFamilies(physical_device_);
    if (indices.graphic_family != indices.presentation_family) {
      std::array<std::uint32_t, 2> family_indices = {
        indices.graphic_family.value(),
        indices.presentation_family.value()
      };
      swapchain_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
      swapchain_info.queueFamilyIndexCount = family_indices.size();
      swapchain_info.pQueueFamilyIndices = family_indices.data();
    }
    else {
      swapchain_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    VkResult result = vkCreateSwapchainKHR(logicaldevice_, &swapchain_info, nullptr, &swap_chain_);
    if (result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);


    vkGetSwapchainImagesKHR(logicaldevice_, swap_chain_, &image_count, swap_chain_images_.data());

  }

  void Graphics::CreateImageViews() {
    swap_chain_image_views_.resize(swap_chain_images_.size());

    auto image_view_iteratior = swap_chain_image_views_.begin();
    for (VkImage image : swap_chain_images_) {
      VkImageViewCreateInfo info = {};
      info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
      info.image = image;
      info.viewType = VK_IMAGE_VIEW_TYPE_2D;
      info.format = surface_format_.format;
      info.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
      info.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
      info.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
      info.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
      info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      info.subresourceRange.baseMipLevel = 0;
      info.subresourceRange.levelCount = 1;
      info.subresourceRange.baseArrayLayer = 0;
      info.subresourceRange.layerCount = 1;

      VkResult result = vkCreateImageView(logicaldevice_, &info, nullptr, &*image_view_iteratior);
      if (result != VK_SUCCESS)
        std::exit(EXIT_FAILURE);

      std::next(image_view_iteratior);
    }


  }

#pragma endregion

#pragma region GRAPHICS_PIPELINE

  VkShaderModule Graphics::CreateShaderModule(gsl::span<std::uint8_t> buffer) {

    if (buffer.empty()) {
      return VK_NULL_HANDLE;
    }

    VkShaderModuleCreateInfo info = {};
    info.sType = VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT;
    info.codeSize = buffer.size();
    //pointer to the code
    info.pCode = reinterpret_cast<std::uint32_t*>(buffer.data());

    //shader_module storing var
    VkShaderModule shader_module;
    VkResult result = vkCreateShaderModule(logicaldevice_, &info , nullptr , &shader_module);

    if (result != VK_SUCCESS)
      return VK_NULL_HANDLE;

    return shader_module;

  }

  void Graphics::CreateGraphicsPipeline() {
    std::vector<uint8_t> basic_vertex_data = veng::ReadFile("./basic.vert.spv");
    VkShaderModule vertex_shader = CreateShaderModule(basic_vertex_data);
    gsl::final_action _destroy_vertex([this,vertex_shader]() {
      vkDestroyShaderModule(logicaldevice_, vertex_shader, nullptr); });


    std::vector<uint8_t> basic_fragment_data = veng::ReadFile("./basic.frag.spv");
    VkShaderModule fragment_shader = CreateShaderModule(basic_fragment_data);
    gsl::final_action _destroy_fragment([this, fragment_shader]() {
      vkDestroyShaderModule(logicaldevice_, fragment_shader, nullptr); });


    if (vertex_shader == VK_NULL_HANDLE || fragment_shader == VK_NULL_HANDLE)
      std::exit(EXIT_FAILURE);

    VkPipelineShaderStageCreateInfo vertex_stage_info = {};
    vertex_stage_info.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertex_stage_info.stage = VK_SHADER_STAGE_VERTEX_BIT;
    vertex_stage_info.module = vertex_shader;
    vertex_stage_info.pName = "main";

    VkPipelineShaderStageCreateInfo fragment_stage_info = {};
    fragment_stage_info.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragment_stage_info.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragment_stage_info.module = fragment_shader;
    fragment_stage_info.pName = "main";


    std::array<VkPipelineShaderStageCreateInfo,2> stage_infos= { vertex_stage_info , fragment_stage_info };

    std::array<VkDynamicState, 2> dynamic_states = {
      VK_DYNAMIC_STATE_VIEWPORT,
      VK_DYNAMIC_STATE_SCISSOR
    };

    VkPipelineDynamicStateCreateInfo dynamic_state_info = {};
    dynamic_state_info.sType = VK_STRUCTURE_TYPE_PIPELINE_CREATE_INFO_KHR;
    dynamic_state_info.dynamicStateCount = dynamic_states.size();
    dynamic_state_info.pDynamicStates = dynamic_states.data();


    VkViewport viewport = GetViewport();

    VkRect2D scissor = GetScissors();

    VkPipelineViewportStateCreateInfo viewport_info = {};
    viewport_info.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewport_info.viewportCount = 1;
    viewport_info.scissorCount = 1;
    viewport_info.pViewports = &viewport;
    viewport_info.pScissors = &scissor;


    VkPipelineVertexInputStateCreateInfo vertex_input_info = {};
    vertex_input_info.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertex_input_info.vertexAttributeDescriptionCount = 0;
    vertex_input_info.vertexBindingDescriptionCount = 0;


    VkPipelineInputAssemblyStateCreateInfo input_assembly_info = {};
    input_assembly_info.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    input_assembly_info.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    input_assembly_info.primitiveRestartEnable = VK_FALSE;


    VkPipelineRasterizationStateCreateInfo rasterization_state_info = {};
    rasterization_state_info.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterization_state_info.depthClampEnable = VK_FALSE;
    rasterization_state_info.rasterizerDiscardEnable = VK_FALSE;
    rasterization_state_info.polygonMode = VK_POLYGON_MODE_FILL;
    rasterization_state_info.lineWidth = 1.0f;
    rasterization_state_info.cullMode = VK_CULL_MODE_NONE;
    rasterization_state_info.frontFace = VK_FRONT_FACE_CLOCKWISE;
    rasterization_state_info.depthBiasEnable = VK_FALSE;


    VkPipelineMultisampleStateCreateInfo multisampling_info = {};
    multisampling_info.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling_info.sampleShadingEnable = VK_FALSE;
    multisampling_info.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;



    VkPipelineColorBlendAttachmentState color_blend_attachment = {};
    color_blend_attachment.blendEnable = VK_FALSE;
    color_blend_attachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
      VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

    VkPipelineColorBlendStateCreateInfo color_blend_info = {};
    color_blend_info.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    color_blend_info.logicOpEnable = VK_FALSE;
    color_blend_info.attachmentCount = 1;
    color_blend_info.pAttachments = &color_blend_attachment;



    VkPipelineLayoutCreateInfo layout_info = {};
    layout_info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;

    VkResult layout_result = vkCreatePipelineLayout(logicaldevice_, &layout_info, nullptr, &pipeline_layout_);
    if (layout_result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);


    VkGraphicsPipelineCreateInfo pipeline_info = {};
    pipeline_info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipeline_info.stageCount = stage_infos.size();
    pipeline_info.pStages = stage_infos.data();
    pipeline_info.pVertexInputState = &vertex_input_info;
    pipeline_info.pInputAssemblyState = &input_assembly_info;
    pipeline_info.pViewportState = &viewport_info;
    pipeline_info.pRasterizationState = &rasterization_state_info;
    pipeline_info.pMultisampleState = &multisampling_info;
    pipeline_info.pDepthStencilState = nullptr;
    pipeline_info.pColorBlendState = &color_blend_info;
    pipeline_info.pDynamicState = &dynamic_state_info;
    pipeline_info.layout = pipeline_layout_;
    pipeline_info.renderPass = render_pass_;
    pipeline_info.subpass = 0;



    VkResult pipeline_result = vkCreateGraphicsPipelines(logicaldevice_, nullptr, 1, &pipeline_info, nullptr, &pipeline_);

    if (pipeline_result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);

  }

  VkViewport Graphics::GetViewport() {

    VkViewport viewport = {};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<std::float_t>(extent_.width);
    viewport.height = static_cast<std::float_t>(extent_.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    return viewport;

  }
  VkRect2D Graphics::GetScissors() {
    VkRect2D scissor = {};
    scissor.offset = { 0,0 };
    scissor.extent = extent_;
    return scissor;

  }

  void Graphics::CreateRenderPass() {
    VkAttachmentDescription color_attachment = {};
    color_attachment.format = surface_format_.format;
    color_attachment.samples = VK_SAMPLE_COUNT_1_BIT;
    color_attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    color_attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    color_attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    color_attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    color_attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    color_attachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference color_attachment_ref = {};
    color_attachment_ref.attachment = 0;
    color_attachment_ref.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription main_subpass = {};
    main_subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    main_subpass.colorAttachmentCount = 1;
    main_subpass.pColorAttachments = &color_attachment_ref;


    VkRenderPassCreateInfo render_pass_info = {};
    render_pass_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    render_pass_info.attachmentCount = 1;
    render_pass_info.pAttachments = &color_attachment;
    render_pass_info.subpassCount = 1;
    render_pass_info.pSubpasses = &main_subpass;



    VkResult result = vkCreateRenderPass(logicaldevice_, &render_pass_info, nullptr, &render_pass_);
    if (result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);

  }

#pragma endregion

#pragma region DRAWING

  void Graphics::CreateFramebuffers() {
    swap_chain_framebuffers_.resize(swap_chain_image_views_.size());

    for (std::uint32_t i = 0; i < swap_chain_image_views_.size(); i++)
    {
      VkFramebufferCreateInfo info = {};
      info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
      info.renderPass = render_pass_;
      info.attachmentCount = 1;
      info.pAttachments = &swap_chain_image_views_[i];
      info.width = extent_.width;
      info.height = extent_.height;
      info.layers = 1;


      VkResult result = vkCreateFramebuffer(logicaldevice_, &info, nullptr, &swap_chain_framebuffers_[i]);
      if (result != VK_SUCCESS)
        std::exit(EXIT_FAILURE);
    }
  }


  void Graphics::CreateCommandPool() {

    QueueFamilyIndecies indices = FindQueueFamilies(physical_device_);
    VkCommandPoolCreateInfo pool_info = {};
    pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    pool_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    pool_info.queueFamilyIndex = indices.graphic_family.value();


    VkResult result = vkCreateCommandPool(logicaldevice_, &pool_info, nullptr, &command_pool_);
    if (result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);


  }
  void Graphics::CreateCommandBuffer() {

    VkCommandBufferAllocateInfo info = {};
    info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    info.commandPool = command_pool_;
    info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    info.commandBufferCount = 1;



    VkResult result = vkAllocateCommandBuffers(logicaldevice_, &info, &command_buffer_);
  if (result != VK_SUCCESS)
      std::exit(EXIT_FAILURE);
  }


  void Graphics::BeginCommands(std::uint32_t current_image_index) {
    VkCommandBufferBeginInfo begin_info = {};
    begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    VkResult begin_state_result = vkBeginCommandBuffer(command_buffer_, &begin_info);
    if (begin_state_result != VK_SUCCESS)
      throw std::runtime_error("failed to begin command buffer!!!");


    VkRenderPassBeginInfo render_pass_begin_info = {};
    render_pass_begin_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    render_pass_begin_info.renderPass = render_pass_;
    render_pass_begin_info.framebuffer = swap_chain_framebuffers_[current_image_index];
    render_pass_begin_info.renderArea.offset = { 0,0 };
    render_pass_begin_info.renderArea.extent = extent_;

    VkClearValue clear_color = { {{0.0f,0.0f,0.0f,1.0f}} };
    render_pass_begin_info.clearValueCount = 1;
    render_pass_begin_info.pClearValues = &clear_color;

    vkCmdBeginRenderPass(command_buffer_, &render_pass_begin_info, VK_SUBPASS_CONTENTS_INLINE);

    vkCmdBindPipeline(command_buffer_, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);

    VkViewport viewport = GetViewport();
    VkRect2D scissors = GetScissors();

    vkCmdSetViewport(command_buffer_, 0, 1, &viewport);

    vkCmdSetScissor(command_buffer_, 0, 1, &scissors);


  }
  void Graphics::RederTrinagle() {

    vkCmdDraw(command_buffer_, 3, 1, 0, 0);

  }
  void Graphics::EndCommands() {
    vkCmdEndRenderPass(command_buffer_);
    VkResult end_buffer_result = vkEndCommandBuffer(command_buffer_);

    if (end_buffer_result != VK_SUCCESS)
    {
      throw std::runtime_error("!Failed to record command buffer");
    }
  }

#pragma endregion

  Graphics::Graphics(gsl::not_null<Window*> window) :window_(window) {
    #if !defined(NDEBUG)
          validation_enabled_ = true;
    #endif
    InitializeVulkan();
  }
  Graphics::~Graphics() {
    if (logicaldevice_ != nullptr)
    {
      if (command_pool_ != nullptr)
      {
        vkDestroyCommandPool(logicaldevice_, command_pool_, nullptr);
      }
      for (VkFramebuffer framebuffer : swap_chain_framebuffers_)
      {
         vkDestroyFramebuffer(logicaldevice_, framebuffer, nullptr);
      }
      if (pipeline_ != nullptr)
      {
        vkDestroyPipeline(logicaldevice_, pipeline_, nullptr);
      }
      if (pipeline_layout_ != VK_NULL_HANDLE)
      {
        vkDestroyPipelineLayout(logicaldevice_, pipeline_layout_, nullptr);
      }
      if (render_pass_ != nullptr)
      {
        vkDestroyRenderPass(logicaldevice_, render_pass_, nullptr);
      }
      
      for (VkImageView image_view : swap_chain_image_views_)
      {
        vkDestroyImageView(logicaldevice_,image_view,nullptr);
      }

      if (swap_chain_ != nullptr)
      {
        vkDestroySwapchainKHR(logicaldevice_,swap_chain_, nullptr);
      }
      vkDestroyDevice(logicaldevice_,nullptr);
     }
    if (instance_ != nullptr) {
      if (surface_ != nullptr)
      {
        vkDestroySurfaceKHR(instance_, surface_, nullptr);
      }
      if (debug_messenger_ != nullptr)
      {
        vkDestroyDebugUtilsMessengerEXT(instance_, debug_messenger_, nullptr); 
      }
      vkDestroyInstance(instance_, nullptr);
    }
  }

  void Graphics::InitializeVulkan() {
    \
      try {
    CreateInstance();
    SetupDebugMessenger();
    CreateSurface();
    PickPhysicalDevice();
    CreateLogicalDeviceAndQueues();
    CreateSwapChain();
    CreateRenderPass();
    CreateGraphicsPipeline();
    CreateFramebuffers();
    CreateCommandPool();
    CreateCommandBuffer();
  }
    catch (const std::exception& e) {
      spdlog::error("Vulkan Init Failed: {}", e.what());
      return ;
    }
  }  
}
