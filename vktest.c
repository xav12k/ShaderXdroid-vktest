#include <android/log.h>
#include <android/native_activity.h>
#include <string.h>
#include <vulkan/vulkan.h>

#define TAG "SXTEST"
#define LOG(...) __android_log_print(ANDROID_LOG_INFO, TAG, __VA_ARGS__)

static void run_test(void) {
    uint32_t n = 0;
    vkEnumerateInstanceLayerProperties(&n, NULL);
    VkLayerProperties lp[64];
    if (n > 64) n = 64;
    vkEnumerateInstanceLayerProperties(&n, lp);
    int found = 0;
    LOG("instance layers visible: %u", n);
    for (uint32_t i = 0; i < n; i++) {
        LOG("  layer: %s", lp[i].layerName);
        if (strstr(lp[i].layerName, "VKBASALT")) found = 1;
    }
    LOG("RESULT layer_listed=%s", found ? "YES" : "NO");

    VkApplicationInfo ai = {VK_STRUCTURE_TYPE_APPLICATION_INFO};
    ai.pApplicationName = "sxtest";
    ai.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &ai;
    VkInstance inst;
    VkResult r = vkCreateInstance(&ici, NULL, &inst);
    LOG("RESULT vkCreateInstance=%d", (int)r);
    if (r != VK_SUCCESS) return;

    uint32_t pc = 0;
    vkEnumeratePhysicalDevices(inst, &pc, NULL);
    LOG("physical devices: %u", pc);
    if (pc > 0) {
        VkPhysicalDevice pd[8];
        if (pc > 8) pc = 8;
        vkEnumeratePhysicalDevices(inst, &pc, pd);
        VkPhysicalDeviceProperties pr;
        vkGetPhysicalDeviceProperties(pd[0], &pr);
        LOG("gpu: %s", pr.deviceName);
        float prio = 1.0f;
        VkDeviceQueueCreateInfo qi = {VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
        qi.queueFamilyIndex = 0;
        qi.queueCount = 1;
        qi.pQueuePriorities = &prio;
        VkDeviceCreateInfo di = {VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
        di.queueCreateInfoCount = 1;
        di.pQueueCreateInfos = &qi;
        VkDevice dev;
        r = vkCreateDevice(pd[0], &di, NULL, &dev);
        LOG("RESULT vkCreateDevice=%d", (int)r);
        if (r == VK_SUCCESS) vkDestroyDevice(dev, NULL);
    }
    vkDestroyInstance(inst, NULL);
    LOG("RESULT done");
}

void ANativeActivity_onCreate(ANativeActivity *activity, void *state, size_t size) {
    (void)state; (void)size;
    run_test();
    ANativeActivity_finish(activity);
}
