/* Graphics smoke test for the iOS port.
 *
 * Exercises the part of the port that has nothing to do with the game: SDL's
 * uikit Vulkan backend, MoltenVK, and dxvk's D3D9 device creation on top of
 * Metal. It creates a real IDirect3DDevice9, clears and presents frames, then
 * prints "SMOKE: PASS" and exits. It needs no game files, so CI can run it in
 * the simulator and answer "does D3D9-over-Metal work here?" before anyone
 * invests in the full build. */
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#include <vulkan/vulkan.h>

#include "d3d9.h"

static bool g_failed = false;

static void say(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    fputc('\n', stdout);
    fflush(stdout);
}

static void check(bool ok, const char *what) {
    say("SMOKE: %-4s %s", ok ? "ok" : "FAIL", what);
    if (!ok)
        g_failed = true;
}

/* Raw MoltenVK probe: separates "Metal gives us a device" from "dxvk accepts
 * the device", which are different failure modes. */
static void probe_vulkan(SDL_Window *win) {
    if (SDL_Vulkan_LoadLibrary(nullptr) != 0) {
        say("SMOKE: FAIL SDL_Vulkan_LoadLibrary: %s", SDL_GetError());
        g_failed = true;
        return;
    }

    auto gipa = reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
    if (!gipa) {
        say("SMOKE: FAIL SDL_Vulkan_GetVkGetInstanceProcAddr: %s", SDL_GetError());
        g_failed = true;
        return;
    }

    unsigned extCount = 0;
    if (!SDL_Vulkan_GetInstanceExtensions(win, &extCount, nullptr)) {
        say("SMOKE: FAIL SDL_Vulkan_GetInstanceExtensions: %s", SDL_GetError());
        g_failed = true;
        return;
    }
    std::vector<const char *> exts(extCount + 1, nullptr);
    SDL_Vulkan_GetInstanceExtensions(win, &extCount, exts.data());

    auto enumExt = reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(
        gipa(nullptr, "vkEnumerateInstanceExtensionProperties"));
    bool portability = false;
    if (enumExt) {
        uint32_t avail = 0;
        if (enumExt(nullptr, &avail, nullptr) == VK_SUCCESS && avail) {
            std::vector<VkExtensionProperties> props(avail);
            if (enumExt(nullptr, &avail, props.data()) == VK_SUCCESS) {
                for (uint32_t i = 0; i < avail; i++)
                    if (!strcmp(props[i].extensionName, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME))
                        portability = true;
            }
        }
    }
    if (portability)
        exts[extCount++] = VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME;

    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.pApplicationName = "lb-smoke";
    app.apiVersion = VK_API_VERSION_1_1;

    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    ici.enabledExtensionCount = extCount;
    ici.ppEnabledExtensionNames = exts.data();
    if (portability)
        ici.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;

    VkInstance inst = VK_NULL_HANDLE;
    auto createInstance = reinterpret_cast<PFN_vkCreateInstance>(gipa(nullptr, "vkCreateInstance"));
    VkResult res = createInstance(&ici, nullptr, &inst);
    if (res != VK_SUCCESS) {
        say("SMOKE: FAIL vkCreateInstance -> %d", (int)res);
        g_failed = true;
        return;
    }
    check(true, "vkCreateInstance");

    auto enumDev = reinterpret_cast<PFN_vkEnumeratePhysicalDevices>(
        gipa(inst, "vkEnumeratePhysicalDevices"));
    auto getProps = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
        gipa(inst, "vkGetPhysicalDeviceProperties"));
    uint32_t nDev = 0;
    if (enumDev(inst, &nDev, nullptr) != VK_SUCCESS || nDev == 0) {
        say("SMOKE: FAIL no Vulkan physical devices");
        g_failed = true;
        return;
    }
    std::vector<VkPhysicalDevice> devs(nDev);
    enumDev(inst, &nDev, devs.data());
    for (uint32_t i = 0; i < nDev; i++) {
        VkPhysicalDeviceProperties p;
        getProps(devs[i], &p);
        say("SMOKE: info vulkan device %u: %s (API %u.%u.%u)", i, p.deviceName,
            VK_VERSION_MAJOR(p.apiVersion), VK_VERSION_MINOR(p.apiVersion),
            VK_VERSION_PATCH(p.apiVersion));
    }
    check(true, "Vulkan device enumeration");

    auto destroyInstance = reinterpret_cast<PFN_vkDestroyInstance>(gipa(inst, "vkDestroyInstance"));
    destroyInstance(inst, nullptr);
}

/* The real gate: a D3D9 device through dxvk, which internally builds its own
 * Vulkan instance, device and swapchain on the SDL window's Metal layer. */
static void probe_d3d9(SDL_Window *win, int w, int h) {
    IDirect3D9 *d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) {
        say("SMOKE: FAIL Direct3DCreate9 returned null");
        g_failed = true;
        return;
    }

    UINT adapters = d3d->GetAdapterCount();
    say("SMOKE: info %u adapter(s)", adapters);
    if (adapters == 0) {
        say("SMOKE: FAIL no D3D9 adapters");
        g_failed = true;
        d3d->Release();
        return;
    }

    D3DADAPTER_IDENTIFIER9 ident{};
    if (SUCCEEDED(d3d->GetAdapterIdentifier(D3DADAPTER_DEFAULT, 0, &ident)))
        say("SMOKE: info adapter0 \"%s\" vendor=%04x device=%04x",
            ident.Description, ident.VendorId, ident.DeviceId);

    D3DPRESENT_PARAMETERS pp{};
    pp.BackBufferWidth = (UINT)w;
    pp.BackBufferHeight = (UINT)h;
    pp.BackBufferFormat = D3DFMT_X8R8G8B8;
    pp.BackBufferCount = 1;
    pp.MultiSampleType = D3DMULTISAMPLE_NONE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.hDeviceWindow = (HWND)win;
    pp.Windowed = TRUE;
    pp.EnableAutoDepthStencil = TRUE;
    pp.AutoDepthStencilFormat = D3DFMT_D24S8;
    pp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

    IDirect3DDevice9 *dev = nullptr;
    HRESULT hr = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, (HWND)win,
                                   D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED,
                                   &pp, &dev);
    if (FAILED(hr) || !dev) {
        say("SMOKE: FAIL CreateDevice hr=0x%08x", (unsigned)hr);
        g_failed = true;
        d3d->Release();
        return;
    }
    check(true, "D3D9 CreateDevice");

    check(SUCCEEDED(dev->BeginScene()), "BeginScene");
    check(SUCCEEDED(dev->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                               D3DCOLOR_XRGB(0, 96, 192), 1.0f, 0)),
          "Clear");
    check(SUCCEEDED(dev->EndScene()), "EndScene");
    for (int i = 0; i < 3; i++) {
        check(SUCCEEDED(dev->Present(nullptr, nullptr, nullptr, nullptr)), "Present");
        SDL_PumpEvents();
    }

    dev->Release();
    d3d->Release();
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    setvbuf(stdout, nullptr, _IOLBF, 0);

    say("SMOKE: start on %s", SDL_GetPlatform());
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        say("SMOKE: FAIL SDL_Init: %s", SDL_GetError());
        return 2;
    }

    SDL_Window *win = SDL_CreateWindow("lb-smoke", SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED, 1280, 720,
                                       SDL_WINDOW_VULKAN | SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN);
    if (!win) {
        say("SMOKE: FAIL SDL_CreateWindow: %s", SDL_GetError());
        return 2;
    }
    int w = 0, h = 0;
    SDL_GetWindowSize(win, &w, &h);
    say("SMOKE: info window %dx%d", w, h);

    probe_vulkan(win);
    probe_d3d9(win, w, h);

    say("SMOKE: %s", g_failed ? "FAIL" : "PASS");
    SDL_DestroyWindow(win);
    SDL_Quit();
    exit(g_failed ? 1 : 0);
}
